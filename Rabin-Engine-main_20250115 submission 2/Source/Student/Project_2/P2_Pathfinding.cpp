#include <pch.h>
#include "Projects/ProjectTwo.h"
#include "P2_Pathfinding.h"

#pragma region Extra Credit 
bool ProjectTwo::implemented_floyd_warshall()
{
    return false;
}

bool ProjectTwo::implemented_goal_bounding()
{
    return false;
}
#pragma endregion

bool AStarPather::initialize()
{
    // handle any one-time setup requirements you have

    /*
        If you want to do any map-preprocessing, you'll need to listen
        for the map change message.  It'll look something like this:

        Callback cb = std::bind(&AStarPather::your_function_name, this);
        Messenger::listen_for_message(Messages::MAP_CHANGE, cb);

        There are other alternatives to using std::bind, so feel free to mix it up.
        Callback is just a typedef for std::function<void(void)>, so any std::invoke'able
        object that std::function can wrap will suffice.
    */

    Callback cb = std::bind(&AStarPather::onMapChange, this);
    Messenger::listen_for_message(Messages::MAP_CHANGE, cb);


    return true; // return false if any errors actually occur, to stop engine initialization
}

void AStarPather::shutdown()
{
    /*
        Free any dynamically allocated memory or any other general house-
        keeping you need to do during shutdown.
    */
    while (!openList.empty()) {
        openList.pop();
    }
}

PathResult AStarPather::compute_path(PathRequest& request)
{
    //mapWidth = terrain->get_map_width();
    //mapHeight = terrain->get_map_height();
    /*
        This is where you handle pathing requests, each request has several fields:

        start/goal - start and goal world positions
        path - where you will build the path upon completion, path should be
            start to goal, not goal to start
        heuristic - which heuristic calculation to use
        weight - the heuristic weight to be applied
        newRequest - whether this is the first request for this path, should generally
            be true, unless single step is on

        smoothing - whether to apply smoothing to the path
        rubberBanding - whether to apply rubber banding
        singleStep - whether to perform only a single A* step
        debugColoring - whether to color the grid based on the A* state:
            closed list nodes - yellow
            open list nodes - blue

            use terrain->set_color(row, col, Colors::YourColor);
            also it can be helpful to temporarily use other colors for specific states
            when you are testing your algorithms

        method - which algorithm to use: A*, Floyd-Warshall, JPS+, or goal bounding,
            will be A* generally, unless you implement extra credit features

        The return values are:
            PROCESSING - a path hasn't been found yet, should only be returned in
                single step mode until a path is found
            COMPLETE - a path to the goal was found and has been built in request.path
            IMPOSSIBLE - a path from start to goal does not exist, do not add start position to path
    */

    // WRITE YOUR CODE HERE

    GridPos start = terrain->get_grid_position(request.start);
    GridPos goal = terrain->get_grid_position(request.goal);

    if (request.newRequest) {
        if (!wallCacheValid) {
            initializeWallCache();
        }
        clearNodes();

        if (!terrain->is_valid_grid_position(start) ||
            !terrain->is_valid_grid_position(goal) ||
            terrain->is_wall(start) ||
            terrain->is_wall(goal)) {
            return PathResult::IMPOSSIBLE;
        }

        int startIndex = start.row * mapWidth + start.col;
        Node* startNode = &allNodes[startIndex];

        // Calculate initial heuristic and set as final cost
        uint32_t initialHeuFixed = heuristic(start.row, start.col, goal.row, goal.col, request.settings.heuristic);
        uint32_t weightFixed = floatToFixed(request.settings.weight);
        uint32_t initialFinalFixed = (initialHeuFixed * weightFixed) >> FRACTIONAL_BITS;

        startNode->setFinalCostFixed(initialFinalFixed);
        startNode->setOnOpenList();
        openList.push(startNode);
    }

    const int goalRow = goal.row;
    const int goalCol = goal.col;
    const float heuristicWeight = request.settings.weight;
    const Heuristic heuristicType = request.settings.heuristic;
    const bool debugColoring = request.settings.debugColoring;
    const bool singleStep = request.settings.singleStep;

    while (!openList.empty()) {
        Node* currentNode = openList.pop();

        if (!currentNode) {
            break;
        }

        // Skip nodes that are already on closed list
        if (currentNode->isOnClosedList()) {
            continue;
        }

        const int currentRow = (currentNode->positionAndState >> X_POS_SHIFT) & POS_MASK;
        const int currentCol = (currentNode->positionAndState >> Y_POS_SHIFT) & POS_MASK;
        //const int nodeIndex = currentRow * mapWidth + currentCol;
        const int currentIndex = currentRow * mapWidth + currentCol;
         auto& validNeighbors = allNeighbours[currentIndex].possible;
        const uint16_t weightFixed = floatToFixed(heuristicWeight);

        if (currentRow == goalRow && currentCol == goalCol) {

            pushPath(currentNode, request.path);
            if (request.settings.rubberBanding) {
                applyRubberBanding(request.path);
            }
            return PathResult::COMPLETE;
        }

        currentNode->setOnClosedList();
        if (debugColoring) [[unlikely]] {
            terrain->set_color(currentRow, currentCol, Colors::Yellow);
         }


            // Process neighbors
        for (int i = 0; i < 8; ++i) {
            if (!(validNeighbors & (1 << i))) continue;

            const auto& offset = neighborOffsets[i];
            const int newRow = currentRow + offset.first;
            const int newCol = currentCol + offset.second;

            //const int neighborIndex = (newRow * mapWidth + newCol);
            Node& neighbor = allNodes[getIndex(newRow,newCol)];

            // Skip closed nodes
            //if (neighbor.isOnClosedList()) {
            //    continue;
            //}

            processNeighborFixed(neighbor, currentNode, i, newRow, newCol, goalRow, goalCol,
                heuristicWeight, weightFixed, heuristicType, debugColoring);
        }

        if (singleStep) {
            return PathResult::PROCESSING;
        }
    }

    return PathResult::IMPOSSIBLE;

}