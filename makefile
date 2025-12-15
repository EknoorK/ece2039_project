#Makefile for ECE 2039 Final Project - Traffic Light Controller

#Compile
CC = gcc

#Executable 
STOPLIGHT = traffic

#Build the program
all: $(STOPLIGHT)

$(STOPLIGHT): traffic.c
	$(CC) $(CFLAGS) -o $(STOPLIGHT) traffic.c

#Clean:
clean:
	rm $(STOPLIGHT) 

