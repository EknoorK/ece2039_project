Overview:
My project is simulating the traffic light system at a stoplight. The machine goes through the traffic lights in order from green, yellow, and lastly red to dictate traffic flow. You can also input p when the light is red to get the pedestrian crossing, which will go back to red once the timer ends, and keeps the cycle going. 
The FSM demonstrates real-time state transitions based on both timed events and keyboard inputs.

Building the Program:

To compile: 
make
→ we will use the makefile to compile the code and create an executable - traffic.

To run program:
./traffic

To show help message: 
	./traffic -h 

To clean compiled executable:
	make clean

Program Usage:

When we start the program, it will be in Green state. 
After 10 sec → Yellow 
After 5 sec → Red
After 10 sec → Green

Input:
If ‘p’ is entered, the pedestrian crossing state is triggered for 10 seconds, after which the state goes to red. Only enter ‘p’ when you are in the red state as we can’t have pedestrians crossing when the light is green or yellow.

If ‘q’ is entered, we exit the program. You can enter ‘q’ during any state.

Output:
In the terminal, we print the state of the traffic light whenever we transition to a new state. 

Files: traffic.c and makefile
