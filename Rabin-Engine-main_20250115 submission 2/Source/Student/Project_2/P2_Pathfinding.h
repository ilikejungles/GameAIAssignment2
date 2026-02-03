#pragma once
#include "Misc/PathfindingDetails.hpp"
#include <bitset>
#include <unordered_set>

#ifdef _MSC_VER
#include <intrin.h>  // For MSVC intrinsics
#endif

// Fixed-point constants
static constexpr int FRACTIONAL_BITS = 7;
static constexpr int FIXED_SCALE = 1 << FRACTIONAL_BITS; // 128
static constexpr int MAX_COST_INTEGER = (1 << 9) - 1; // 511 (9 bits for integer part)
static constexpr uint16_t MAX_COST_FIXED = (1 << 16) - 1; // Maximum 16-bit value

// Position and state masks and shifts
static constexpr uint16_t POS_MASK = (1 << 6) - 1; // 6-bit mask (63)
static constexpr uint16_t STATE_MASK = (1 << 4) - 1; // 4-bit mask (15)
static constexpr int X_POS_SHIFT = 10; // Bits 15-10 for X
static constexpr int Y_POS_SHIFT = 4;  // Bits 9-4 for Y
static constexpr int STATE_SHIFT = 0;  // Bits 3-0 for state

// Parent index constants
static constexpr uint16_t NO_PARENT = 0xFFFF; // All 16 bits set (65535)

// State flags (using 4 bits, so we can have more states if needed)
static constexpr uint16_t STATE_NEITHER = 0;
static constexpr uint16_t STATE_OPEN = 1;
static constexpr uint16_t STATE_CLOSED = 2;

static constexpr std::array<uint16_t, 8> neighbourCostsFixed{
    181,128,181,128,128,181,128,181
};


// Pre-calculated neighbor offsets for cache efficiency
static constexpr std::array<std::pair<int, int>, 8> neighborOffsets = { {
    {-1, -1}, {-1, 0}, {-1, 1},
    {0, -1},           {0, 1},
    {1, -1},  {1, 0},  {1, 1}
} };


// Pre-calculated diagonal validity check offsets
static constexpr std::array<std::array<std::pair<int, int>, 2>, 8> diagonalCheckOffsets = { {
    {{{-1, 0}, {0, -1}}}, // for (-1,-1): check (-1,0) and (0,-1)
    {{{0, 0}, {0, 0}}},   // for (-1,0): no diagonal check needed
    {{{-1, 0}, {0, 1}}},  // for (-1,1): check (-1,0) and (0,1)
    {{{0, 0}, {0, 0}}},   // for (0,-1): no diagonal check needed
    {{{0, 0}, {0, 0}}},   // for (0,1): no diagonal check needed
    {{{1, 0}, {0, -1}}},  // for (1,-1): check (1,0) and (0,-1)
    {{{0, 0}, {0, 0}}},   // for (1,0): no diagonal check needed
    {{{1, 0}, {0, 1}}}    // for (1,1): check (1,0) and (0,1)
} };

static constexpr std::array<int, 8> canonicalOrder = {
    0, 2, 5, 7,  // Diagonals first: NW, NE, SW, SE
    1, 3, 4, 6   // Straights second: N, W, E, S
};

// Direction mappings for parent-child relationships
static constexpr std::array<std::array<int, 8>, 8> naturalDirections = { {
        // From direction 0 (NW): prioritize continuing NW, then adjacent diagonals, then straights
        {0, 2, 5, 1, 3, 7, 4, 6},
        // From direction 1 (N): prioritize continuing N, then adjacent directions
        {1, 0, 2, 3, 4, 7, 5, 6},
        // From direction 2 (NE): prioritize continuing NE, then adjacent diagonals
        {2, 0, 7, 1, 4, 5, 3, 6},
        // From direction 3 (W): prioritize continuing W, then adjacent directions
        {3, 0, 5, 1, 6, 2, 4, 7},
        // From direction 4 (E): prioritize continuing E, then adjacent directions
        {4, 2, 7, 1, 6, 0, 3, 5},
        // From direction 5 (SW): prioritize continuing SW, then adjacent diagonals
        {5, 0, 3, 6, 7, 2, 1, 4},
        // From direction 6 (S): prioritize continuing S, then adjacent directions
        {6, 5, 7, 3, 4, 0, 1, 2},
        // From direction 7 (SE): prioritize continuing SE, then adjacent diagonals
        {7, 2, 4, 5, 6, 0, 1, 3}
    } };

// --- Conversion utilities ---
static __forceinline uint16_t floatToFixed(float value) {
    if (value < 0.0f) value = 0.0f;

    // Calculate maximum representable value
    static constexpr float MAX_REPRESENTABLE_VALUE = static_cast<float>(MAX_COST_FIXED) / FIXED_SCALE;
    if (value > MAX_REPRESENTABLE_VALUE) value = MAX_REPRESENTABLE_VALUE;

    return static_cast<uint16_t>(value * FIXED_SCALE + 0.5f); // +0.5f for rounding
}

static __forceinline float fixedToFloat(uint16_t value) {
    return static_cast<float>(value) / FIXED_SCALE;
}   



constexpr uint16_t SQRT2FIXED = 181;
constexpr uint16_t ONEFIXED = 128;

class Node {
public:
    uint16_t finalCostFixed;    // 16-bit: 9 bits integer + 7 bits fractional
    uint16_t givenCostFixed;    // 16-bit: 9 bits integer + 7 bits fractional
    uint16_t parentIndex;       // 16-bit: can handle up to 65535 indices (1600 is well within range)
    uint16_t positionAndState;  // 16-bit: 6 bits X + 6 bits Y + 4 bits state/flags




    Node() {
        finalCostFixed = 0;
        givenCostFixed = 0;
        parentIndex = NO_PARENT;
        positionAndState = 0; // This sets position to (0,0) and state to NEITHER
        
    }

    // --- Position methods ---
    __forceinline int getX() const {
        return (positionAndState >> X_POS_SHIFT) & POS_MASK;
    }


    __forceinline int getY() const {
        return (positionAndState >> Y_POS_SHIFT) & POS_MASK;
    }

    __forceinline void setPosition(int x, int y) {
        positionAndState = (positionAndState & STATE_MASK) | // Preserve state bits
            ((uint16_t)x << X_POS_SHIFT) |
            ((uint16_t)y << Y_POS_SHIFT);
    }

    __forceinline void setState(uint16_t state) {
        positionAndState = (positionAndState & ~STATE_MASK) | (state & STATE_MASK);
    }

    __forceinline bool isNeither() const {
        return (positionAndState & STATE_MASK) == STATE_NEITHER;
    }

    __forceinline bool isOnOpenList() const {
        return (positionAndState & STATE_MASK) == STATE_OPEN;
    }

    __forceinline bool isOnClosedList() const {
        return (positionAndState & STATE_MASK) == STATE_CLOSED;
    }

    __forceinline void setNeither() {
        setState(STATE_NEITHER);
    }

    __forceinline void setOnOpenList() {
        setState(STATE_OPEN);
    }

    __forceinline void setOnClosedList() {
        setState(STATE_CLOSED);
    }

    // --- Parent Index methods ---
    __forceinline uint16_t getParentIndex() const {
        return parentIndex;
    }

    __forceinline void setParentIndex(uint16_t index) {
        parentIndex = index;
    }

    // --- Cost methods (direct fixed-point access) ---
    __forceinline uint16_t getFinalCostFixed() const {
        return finalCostFixed;
    }

    __forceinline void setFinalCostFixed(uint16_t cost) {
        finalCostFixed = cost;
    }

    __forceinline uint16_t getGivenCostFixed() const {
        return givenCostFixed;
    }

    __forceinline void setGivenCostFixed(uint16_t cost) {
        givenCostFixed = cost;
    }



    // --- Float cost wrappers ---
    __forceinline void setFinalCost(float cost) {
        setFinalCostFixed(floatToFixed(cost));
    }

    __forceinline float getFinalCost() const {
        return fixedToFloat(getFinalCostFixed());
    }

    __forceinline void setGivenCost(float cost) {
        setGivenCostFixed(floatToFixed(cost));
    }

    __forceinline float getGivenCost() const {
        return fixedToFloat(getGivenCostFixed());
    }
};


class BucketQueue {
private:
    std::array<std::vector<Node*>, 1024> buckets;
    std::array<uint16_t, 1024> frontIndices;  // Track front index for each bucket
    size_t minBucket;
    size_t maxBucket;
    bool isEmpty;

public:
    BucketQueue() : minBucket(0), maxBucket(0), isEmpty(true) {
        for (auto& bucket : buckets) {
            bucket.reserve(16);
        }
        frontIndices.fill(0);
    }

    inline void clear() {
        for (size_t i = minBucket; i <= maxBucket && i < buckets.size(); ++i) {
            buckets[i].clear();
            frontIndices[i] = 0;
        }
        minBucket = 0;
        maxBucket = 0;
        isEmpty = true;
    }

    inline bool empty() const {
        return isEmpty;
    }

    inline void push(Node* node) {
        //if (!node) [[unlikely]] return;

        uint32_t cost = node->finalCostFixed;
        size_t bucketIndex = cost >> 4;

        if (bucketIndex >= buckets.size()) {
            bucketIndex = buckets.size() - 1;
        }

        buckets[bucketIndex].push_back(node);

        if (isEmpty) {
            minBucket = maxBucket = bucketIndex;
            isEmpty = false;
        }
        else {
            if (bucketIndex < minBucket) minBucket = bucketIndex;
            if (bucketIndex > maxBucket) maxBucket = bucketIndex;
        }
    }

    inline Node* pop() {
        //if (isEmpty) return nullptr;

        while (minBucket <= maxBucket) {
            auto& bucket = buckets[minBucket];
            auto& frontIdx = frontIndices[minBucket];

            if (frontIdx < bucket.size()) {
                return bucket[frontIdx++];
            }

            // Bucket exhausted, clean up and move to next
            buckets[minBucket].clear();
            frontIndices[minBucket] = 0;
            minBucket++;
        }

        isEmpty = true;
        return nullptr;
    }
};


struct precomNeighbour {
    uint8_t possible; // Each bit represents a neighbor direction (0-7)

};

class AStarPather
{
public:
    /*
        The class should be default constructible, so you might need to define a constructor.
        If needed, you can modify the framework where the class is constructed in the
        initialize functions of ProjectTwo and ProjectThree.
    */

    /* ************************************************** */
    // DO NOT MODIFY THESE SIGNATURES
    bool initialize();
    void shutdown();
    PathResult compute_path(PathRequest& request);
    /* ************************************************** */

    /*
        You should create whatever functions, variables, or classes you need.
        It doesn't all need to be in this header and cpp, structure it whatever way
        makes sense to you.
    */

    std::array<Node, 1600> allNodes;  // NEW - 1D contiguous storage (40x40 = 1600)
    //std::priority_queue<Node*, std::vector<Node*>, compareNodes> openList;
    BucketQueue openList; // Best if costs are mostly integers
    //std::vector<Node*> heap;
    //std::unordered_map<Node*, size_t> nodeIndexMap;
    int mapWidth = 0, mapHeight = 0;
    std::bitset<1600> wallCache;
    bool wallCacheValid = false;

    std::array<precomNeighbour, 1600> allNeighbours;


    void onMapChange() {
        //maxFinalCost = 0;
        mapWidth = terrain->get_map_width();
        mapHeight = terrain->get_map_height();
        wallCache.reset(); // Clear all bits
        for (int row = 0; row < mapHeight; ++row) {
            for (int col = 0; col < mapWidth; ++col) {
                if (terrain->is_wall(row, col)) {
                    wallCache[getIndex(row, col)] = true;

                }
            }
        }
        for (int row = 0; row < mapHeight; ++row) {
            for (int col = 0; col < mapWidth; ++col) {
                //int index = row * mapWidth + col;
                allNodes[getIndex(row,col)].setPosition(row, col);
            }
        }

        // Precompute valid neighbors for each node
        for (int row = 0; row < mapHeight; ++row) {
            for (int col = 0; col < mapWidth; ++col) {
                int nodeIndex = getIndex(row, col);
                allNeighbours[nodeIndex].possible = 0; // Clear all neighbor bits

                // Check all 8 possible neighbors
                for (int neighborDir = 0; neighborDir < 8; ++neighborDir) {
                    const auto& offset = neighborOffsets[neighborDir];
                    const int newRow = row + offset.first;
                    const int newCol = col + offset.second;

                    // Check bounds
                    if (newRow < 0 || newRow >= mapHeight || newCol < 0 || newCol >= mapWidth) {
                        continue; // Out of bounds, bit remains 0
                    }

                    // Check if neighbor is a wall
                    if (isNeighbourWall(newRow, newCol)) {
                        continue; // Wall, bit remains 0
                    }

                    // For diagonal movements, check diagonal validity
                    if (abs(offset.first) == 1 && abs(offset.second) == 1) {
                        // This is a diagonal movement, check the two orthogonal cells
                        const auto& checks = diagonalCheckOffsets[neighborDir];
                        const int ortho1Row = row + checks[0].first;
                        const int ortho1Col = col + checks[0].second;
                        const int ortho2Row = row + checks[1].first;
                        const int ortho2Col = col + checks[1].second;

                        // Check if either orthogonal cell is a wall or out of bounds
                        bool ortho1Valid = (ortho1Row >= 0 && ortho1Row < mapHeight &&
                            ortho1Col >= 0 && ortho1Col < mapWidth &&
                            !isNeighbourWall(ortho1Row, ortho1Col));

                        bool ortho2Valid = (ortho2Row >= 0 && ortho2Row < mapHeight &&
                            ortho2Col >= 0 && ortho2Col < mapWidth &&
                            !isNeighbourWall(ortho2Row, ortho2Col));

                        // Diagonal movement is only valid if both orthogonal cells are valid
                        if (!ortho1Valid || !ortho2Valid) {
                            continue; // Invalid diagonal, bit remains 0
                        }
                    }

                    // If we reach here, the neighbor is valid
                    allNeighbours[nodeIndex].possible |= (1 << neighborDir);
                }
            }
        }


    }

    __forceinline bool isNeighbourWall(int row, int col) const {
        return wallCache[row * mapWidth + col];
    }

    // Inline helper functions for performance
    __forceinline int getIndex(int row, int col) const {
        return row * mapWidth + col; // Fixed indexing to match your original
    }

    __forceinline void initializeWallCache() {
        wallCache.reset(); // Clear all bits
        for (int row = 0; row < mapHeight; ++row) {
            for (int col = 0; col < mapWidth; ++col) {
                if (terrain->is_wall(row, col)) {
                    wallCache[getIndex(row, col)] = true;
                }
            }
        }
        wallCacheValid = true;
    }



    __forceinline void clearNodes() {
        openList.clear();
        for (int i = 0; i < mapWidth * mapHeight; ++i) {
            Node& node = allNodes[i];
            node.setNeither();
            node.setFinalCostFixed(0);
            node.setGivenCostFixed(0);
            node.setParentIndex(NO_PARENT);
        }
    }

    __forceinline uint32_t isqrt(uint32_t n) {
        if (n == 0) return 0;

        uint32_t x = n;
        uint32_t y = (x + 1) / 2;

        while (y < x) {
            x = y;
            y = (x + n / x) / 2;
        }
        return x;
    }
    __forceinline uint32_t heuristic(int startX, int startY, int goalX, int goalY, Heuristic heu) {
        int xDist = abs(goalX - startX);
        int yDist = abs(goalY - startY);
        if (heu == Heuristic::OCTILE) {

            int diagSteps = std::min(xDist, yDist);
            int straightSteps = abs(xDist - yDist);
            return (diagSteps * SQRT2FIXED) + (straightSteps << FRACTIONAL_BITS);
        }
        else if (heu == Heuristic::MANHATTAN) {
            uint16_t xDistFixed = static_cast<uint32_t>(xDist) << FRACTIONAL_BITS;
            uint16_t yDistFixed = static_cast<uint32_t>(yDist) << FRACTIONAL_BITS;
            return xDistFixed + yDistFixed;
        }
        else if (heu == Heuristic::EUCLIDEAN) {
            uint16_t xSquared = xDist * xDist;
            uint16_t ySquared = yDist * yDist;
            uint16_t sum = xSquared + ySquared;
            return isqrt(sum) << FRACTIONAL_BITS;
        }
        else if (heu == Heuristic::CHEBYSHEV) {
            uint32_t maxDist = std::max(static_cast<uint32_t>(xDist), static_cast<uint32_t>(yDist));
            return maxDist << FRACTIONAL_BITS;
        }
        else if (heu == Heuristic::INCONSISTENT) {
            if ((startX + startY) % 2 > 0) {
                return std::sqrt(xDist * xDist + yDist * yDist);
            }
            else {
                return 0;
            }
        }
        return 0;
    }

    void pushPath(Node* goal, WaypointList& path) {
        path.clear();
        int currentIndex = goal - &allNodes[0];
        std::vector<Vec3> tempPath;

        while (currentIndex != NO_PARENT) {
            Node& currNode = allNodes[currentIndex];
            int row = currNode.getX();
            int col = currNode.getY();
            Vec3 worldPos = terrain->get_world_position(row, col);
            tempPath.push_back(worldPos);
            currentIndex = currNode.getParentIndex();
        }

        for (int i = tempPath.size() - 1; i >= 0; --i) {
            path.push_back(tempPath[i]);
        }
    }

    void applyRubberBanding(WaypointList& path) {
        if (path.size() <= 2) {
            return;
        }

        WaypointList newPath;
        auto currentIt = path.begin();
        newPath.push_back(*currentIt);

        while (currentIt != path.end()) {
            auto nextIt = std::next(currentIt);
            if (nextIt == path.end()) {
                break;
            }

            GridPos currentGrid = terrain->get_grid_position(*currentIt);
            auto farthestReachableIt = nextIt; // Start with immediate next waypoint

            // Try to expand to further waypoints using bounding box expansion
            for (auto testIt = std::next(nextIt); testIt != path.end(); ++testIt) {
                GridPos testGrid = terrain->get_grid_position(*testIt);

                // Check if bounding box expansion from current to test position is valid
                if (isBoundingBoxClear(currentGrid, testGrid)) {
                    farthestReachableIt = testIt;
                }
                else {
                    // Bounding box expansion failed due to walls, stop here
                    break;
                }
            }

            // Move to the farthest reachable waypoint
            currentIt = farthestReachableIt;
            newPath.push_back(*currentIt);
        }

        path = std::move(newPath);
    }

    bool isBoundingBoxClear(const GridPos& start, const GridPos& end) const {
        // Calculate the bounding box
        int minRow = std::min(start.row, end.row);
        int maxRow = std::max(start.row, end.row);
        int minCol = std::min(start.col, end.col);
        int maxCol = std::max(start.col, end.col);

        // Check every cell in the bounding box for walls
        for (int row = minRow; row <= maxRow; ++row) {
            for (int col = minCol; col <= maxCol; ++col) {
                // Check bounds
                if (row < 0 || row >= mapHeight || col < 0 || col >= mapWidth) {
                    return false;
                }

                // If ANY cell in the bounding box is a wall, expansion fails
                if (isNeighbourWall(row, col)) {
                    return false;
                }
            }
        }

        return true;
    }

    bool linePassesThroughCell(const Vec3& start, const Vec3& end, int row, int col) const {
        // Get world coordinates of the cell center
        Vec3 cellWorldPos = terrain->get_world_position(row, col);

        // Get the grid positions
        GridPos startGrid = terrain->get_grid_position(start);
        GridPos endGrid = terrain->get_grid_position(end);

        // Use a simple approach: if the cell is between start and end in both dimensions,
        // then the line likely passes through it
        int minRow = std::min(startGrid.row, endGrid.row);
        int maxRow = std::max(startGrid.row, endGrid.row);
        int minCol = std::min(startGrid.col, endGrid.col);
        int maxCol = std::max(startGrid.col, endGrid.col);

        // If the cell is outside the line's bounding box, it's definitely not intersected
        if (row < minRow || row > maxRow || col < minCol || col > maxCol) {
            return false;
        }

        // For cells within the bounding box, use a more precise check
        float cellLeft = cellWorldPos.x - 0.5f;
        float cellRight = cellWorldPos.x + 0.5f;
        float cellBottom = cellWorldPos.z - 0.5f;
        float cellTop = cellWorldPos.z + 0.5f;

        // Check if line segment intersects the cell rectangle
        Vec3 direction = end - start;

        // If line has zero length, check if start point is in cell
        if (abs(direction.x) < 1e-6f && abs(direction.z) < 1e-6f) {
            return (start.x >= cellLeft && start.x <= cellRight &&
                start.z >= cellBottom && start.z <= cellTop);
        }

        // Calculate t values for line-rectangle intersection
        float tMinX = (direction.x != 0) ? (cellLeft - start.x) / direction.x : -1000.0f;
        float tMaxX = (direction.x != 0) ? (cellRight - start.x) / direction.x : 1000.0f;
        float tMinZ = (direction.z != 0) ? (cellBottom - start.z) / direction.z : -1000.0f;
        float tMaxZ = (direction.z != 0) ? (cellTop - start.z) / direction.z : 1000.0f;

        if (tMinX > tMaxX) std::swap(tMinX, tMaxX);
        if (tMinZ > tMaxZ) std::swap(tMinZ, tMaxZ);

        float tEnter = std::max(tMinX, tMinZ);
        float tExit = std::min(tMaxX, tMaxZ);

        // Line intersects cell if the intersection occurs within [0,1] and ranges overlap
        return (tEnter <= tExit) && (tExit >= 0.0f) && (tEnter <= 1.0f);
    }



    inline void processNeighborFixed(Node& neighbor, const Node* parentNode, int neighborIndex, int newRow, int newCol,
        int goalRow, int goalCol, float heuristicWeight, uint16_t weightFixed,
        Heuristic heuristicType, bool debugColoring) {

        const uint16_t parentGivenFixed = parentNode->givenCostFixed;

        // Calculate costs in fixed-point
        const uint16_t newGivenFixed = parentGivenFixed + neighbourCostsFixed[neighborIndex];
        const uint16_t newHeuFixed = heuristic(newRow, newCol, goalRow, goalCol, heuristicType);
        if (!neighbor.isNeither() && newGivenFixed >= neighbor.getGivenCostFixed()) {
            return;
        }

        const uint16_t weightedHeuFixed = (static_cast<uint32_t>(newHeuFixed) * weightFixed) >> FRACTIONAL_BITS;
        const uint16_t newFinalFixed = newGivenFixed + static_cast<uint16_t>(weightedHeuFixed);
        const uint16_t parentIndex = static_cast<uint16_t>(getIndex(parentNode->getX(), parentNode->getY()));
        neighbor.parentIndex = parentIndex;
        neighbor.givenCostFixed = newGivenFixed;
        neighbor.finalCostFixed = newFinalFixed;
        // Apply heuristic weight (convert weight to fixed-point)
         if (neighbor.isNeither() || (neighbor.isOnOpenList())) {
             neighbor.setOnOpenList();
             openList.push(&neighbor);
         }

        if (debugColoring) [[unlikely]] {
            terrain->set_color(newRow, newCol, Colors::Blue);
            }
    }




};