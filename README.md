# Bouldering Path Optimiser

## Overview
Calculates the most efficient path a climber can take on a bouldering course. Focuses on graph algorithms and algorithmic efficiency. Completed as part of a university computing course

## Technologies Used
- C

## Key Features
- Can calculate the shortest path the climber can take, given his reach
- Can calculate a bouldering path that minimises the energy used by the climber, given their reach and the energy costs of each type of rock
- Can calculate a bouldering path that takes the least number of turns to complete, given the climber's reach, max energy levels, and energy costs of each rock

## How to Run
1. Clone the repository
2. Compile the program using the 'make' command
3. Run the program

## Project Structure
Brief explanation of how the code is organised:
- `climber.h` - header file for functions implemented in climber.c
- `climber.c` - implementations of function prototypes in climber.h, along with implementations of any helper functions used
- `Wall.h` - header file for the wall ADT
- `Wall.c` - implementation of the wall ADT
- `Pq.h` - header file for the priority queue ADT
- `Pq.c` - implementation of the priority queue ADT
- `Queue.h` - header file for the queue ADT
- `Queue.c` - implementation of the queue ADT
- `Makefile` - makefile for the program
- `testClimber.c` - test file for climber functionalities
- `testWall.c` - test file for the wall ADT functionalities

## Design Decisions
- Wall represented by an adjacency matrix due to easy look up, insetion and deletion
    - A graph was used to represent the wall since each rock can be represented as a vertex, and edges represent the climber moving from one rock to another
- Bfs used to calculate the shortest path based on climber reach (key feature 1), since the 'edges' are unweighted
- Dijkstra's algorithm used to implement key feature 2, since the energyCosts to climb a rock can be represented as a weighted edge from one rock to another
- Bfs used to implement key feature 3, since both resting and climbing a rock count as a turn, and resting would allow the climber to potentially climb rocks that reqire much more energy to climb

## Testing
Autotests were given for this assignment. No additional tests were written due to the complexity of the testing involved.
