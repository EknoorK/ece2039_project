#include <stdio.h>
#include <stdlib.h>
#include <sys/select.h> //gives us the select() function
#include <unistd.h> //linux system calls
#include <time.h>
#include <string.h>

//enumerated type to define the traffic light system
typedef enum {
    Green,
    Yellow,
    Red,
    Pedestrian
} State; //type name

int main(int argc, char *argv[]) {
    //-h: help message
    if (argc > 1 && (strcmp(argv[1], "-h") == 0 )) {
        printf("Traffic Light Controller\n");
        printf("Description: My project is stimulating the traffic light system at a stoplight. The machine goes through the traffic lights in order from green, yellow, and lastly red to dictate traffic flow. You can also input p when the light is red to get the pedestrian crossing, which will go back to red once the timer ends.\n");
        printf("Command-line arguments:\n-h: shows help message.");
        printf("User input:\np: requests pedestrian crossing (only during Red Light)\nq: quits the program\n");
        printf("States:\n Green: cars can go (10sec)\n Yellow: cars slow down (5sec)\n Red: cars stop (10sec)\n Pedestrian: pedestrians can cross (10sec)\n");
        return 0;
    }
    
    
    State currentState = Green; //stores the current state of the machine
    int input_p = 0; //tracks whether p has been inputted or not
    time_t start = time(NULL); //stores time

    printf("Traffic light controller started.\n");
    printf("Press 'p' for pedestrian crossing (only during Red light), 'q' to quit.\n");
    printf("State: Green\n");
    //infinite loop 
    while (1) {
        //non-blocking input
        fd_set readfds; //this is the set of files we want to look at
        //we are setting the timeout to 0 since we want the loop to keep running and keep taking input
        struct timeval tv = {0, 0};
        //
        FD_ZERO(&readfds); //clear readfds before we set it to something
        FD_SET(STDIN_FILENO, &readfds); //we add keyboard input to the descriptors to watch for input
        //we use select() checks if any descriptors are ready to be read
        if (select(STDIN_FILENO + 1, &readfds, NULL, NULL, &tv) > 0) {
            //we read one char from the keyboard (p or q)
            char c;
            if (read(STDIN_FILENO, &c, 1) > 0) {
                if (c == 'q') {
                    printf("Exiting program.\n");
                    break;
                }
                else if (c == 'p' && currentState == Red && !input_p) {
                    input_p = 1;
                    currentState = Pedestrian;
                    start = time(NULL);  // start pedestrian timer
                    //print the state
                    printf("State: Pedestrian\n");
                }
            }
        }

        //Timer and transitioning
        //claculate how much time has passed since new state was entered 
        time_t elapsed = time(NULL) - start;
        //using switch cases to the state we are currently in
        switch (currentState) {
            case Green: //when traffic can go
                if (elapsed >= 10) {
                    //if 10 sec are over, we transition to yellow
                    currentState = Yellow;
                    //after transitioning, we reset the timer
                    start = time(NULL);
                    //terminal output display
                    printf("State: Yellow\n");
                }
                break; 

            case Yellow: //when traffic slows down
                if (elapsed >= 5) {
                    //if over 5 sec are over, we transition to red
                    currentState = Red;
                    //after transitioning, we reset the timer
                    start = time(NULL);
                    //terminal output display
                    printf("State: Red\n");
                }
                break;

            case Red: //when traffic is stopped
                if (elapsed >= 10) {
                    //if over 10 sec, we transition to green
                    currentState = Green;
                    //reset timer
                    start = time(NULL);
                    //terminal output display
                    printf("State: Green\n");
                }
                break;

            case Pedestrian: //pedestrian crossing
                if (elapsed >= 10) {
                    //if over 10 sec, transition to red 
                    currentState = Red;
                    //reset timer for Red
                    start = time(NULL);  
                    //terminal output display
                    printf("State: Red\n");
                }
                break;
        }

        usleep(100000); // 100ms delay to reduce CPU usage
    }

    return 0;
}


