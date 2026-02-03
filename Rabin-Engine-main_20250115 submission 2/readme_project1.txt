Student Name:
Elijah Teo Rui Jie
Project Name:
Bird Whisperer
What I implemented:
There are 25 total birds that you can interact with. Red birds will not always listen to you, green birds are nice and obedient and will follow you (even if they are doing something else). There are 10 of each green and Red. The other 5 birds just exist.
Directions (if needed):
Pressing the A key will tell all the birds to do whatever they want.
Pressing the C key will call the green birds to you. They like seeing you get bigger.
the red birds are a bit bashful and will come to you only sometimes (and if they aren't doing anything). They also like seeing you get smaller.
the black birds are just chilling and will start raving after pressing 1, pressing 0 will send them back to vibing. Please note that I
was not able to get the music to stop playing on failure as such please do not keep pressing the keys 1 and 0 until after the sound finishes playing
When you scroll the man model will scale up and down based on you scrolling up or down. The birds will also react to your scale changing.


What I liked about the project and framework:
It was fun being able to do what ever I wanted and what really stuck with me was honestly how simple the editor was to use

What I disliked about the project and framework:
I didn't really enjoy having to make so many nodes just to make the NPCs do what I want
I also had to implement my own scroll wheel handler along with triggered keys

Any difficulties I experienced while doing the project:
This is mainly just gripes I have about the frame work in general, I honestly do not know how the audio manager works, because I attempt to call
the stop music function but it doesn't seem to work. Probably just my understand lacking, I would prefer if there was a tutorial on how to properly use it so that I don't destroy your ears (I apologize if they hurt after trying my project).

I also struggled in really making the inputs I want work, I think it would be better if they were just pre implemented by either you or the TA's because my implementation probably will not be good in many people's eyes. 

Hours spent:
16
New selector node (name):

New decorator nodes (names):
D_AlwaysFail
D_CheckCFourTimes
D_Inverter
D_ScrollDownCheck
D_ScrollUpCheck

10 total nodes (names):
L_AwayFromPlayer
L_Check0Key
L_Check1Key
L_CheckMouseScroll
L_EnterOne
L_EnterVibe
L_FacePlayer
L_PlayAww
L_PlayWee
L_PlayHeli
L_PlayHmph
L_PlayRave
L_PlayOkay
L_PlayCom
L_Rave
L_Spin
L_ToPlayer
4 Behavior trees (names):
NormalTurtle
PlayerTree
TsunTurtle
VibeBird
Extra credit: