// COMP2521 25T3 - Assignment 2
// Implementation of boulder climbing algorithms
// Written by Xingyu Tang (x5691921)

#include <assert.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "climber.h"
#include "Wall.h"
#include "Queue.h"
#include "Pq.h"

#define INFINITE 2147483647
#define NOT_VISITED -1
#define INVALID_INDEX -1

// Structs used
// Used for the queue in Task 4:
// This helps keep track of the climber's energy and their rests
struct status {
	// Index of rock queued
	int ind;
	// Amount of energy left before climbing the rock
	int energyLeft;
	// Did the climber rest at the rock?
	bool rested;
};

// Used for calculating the result in Task 4:
struct result {
	// Array containing the list of rocks in the solution
	struct rock *sol;
	// Maximum capacity of the sol array
	int capacity;
};


// Helper functions used
// Task 2
static struct rock *mallocRocksArray(int numElements);
static int bfs(Wall w, struct rock *solution, int reach, Colour colour);
static int *initialiseIntArray(int numElements, int defaultValue);
static int *initialiseIntPtr(int value);
static double distance(struct rock rock1, struct rock rock2);
static int constructPath(Wall w, struct rock *solution, int *pred, 
	struct rock *rocks, int last, int reach);

// Task 3
static int dijkstra(Wall w, int reach, struct rock *sol, struct rock *rocks,
	int energyCosts[NUM_COLOURS]);

// Task 4
static struct result *initialiseResultPtr(int capacity);
static int minTurnSol(Wall w, int reach, struct result *r, struct rock *rocks,
	int energyCosts[NUM_COLOURS], int maxEnergy);
static void queueEnqueueStatus(Queue q, int ind, int energyLeft, bool rested);
static int compareSol(Wall w, struct result *r, int solLen, int *pred, 
	struct rock *rocks, int last, int energyCosts[NUM_COLOURS], int reach, 
	int maxEnergy);
static int constructSol(Wall w, struct result *r, int *pred, 
	struct rock *rocks, int last, int reach, int maxEnergy, 
	int energyCosts[NUM_COLOURS]);
static int appendRock(struct result *r, struct rock src, int solLen);
static void copyResult(struct result *dest, struct rock *src, int newLen);
static void pickBetterSol(struct result *r, struct result *alt, int solLen, 
	int maxEnergy, int energyCosts[NUM_COLOURS]);
static bool areRocksEqual(struct rock r1, struct rock r2);


struct path findShortestPath(Wall w, int reach, Colour colour) {
	if (WallNumRocks(w) == 0) {
		struct path p = {0, NULL};
		return p;
	}

	struct rock *solution = mallocRocksArray(WallNumRocks(w));
	int numRocks = bfs(w, solution, reach, colour);

	struct path p;
	p.numRocks = numRocks;
	// If number of rocks in solution == 0, solution doesn't exist
	if (numRocks == 0) {
		free(solution);
		p.rocks = NULL;
	} else {
		p.rocks = solution;
	}
	return p;
}

// Mallocs a struct rock array with numElements elements and returns it
static struct rock *mallocRocksArray(int numElements) {
	struct rock *rocks = malloc(numElements * sizeof(struct rock));
	if (rocks == NULL) {
		perror("malloc");
		exit(EXIT_FAILURE);
	}
	return rocks;
}

// Conducts a breath-first search on the wall
// Returns the number of rocks you need to climb for the shortest path
// Rough structure based on the bfs search pseudocode from W5L1 slides:
// https://cgi.cse.unsw.edu.au/~cs2521/25T3/lectures/slides/week05lec01-graph-traversal.pdf
static int bfs(Wall w, struct rock *solution, int reach, Colour colour) {
	struct rock *rocks = mallocRocksArray(WallNumRocks(w));
	// Gets number of rocks of that colour;
	int numColoured = WallGetColouredRocksInRange(
		w, INVALID_INDEX, INVALID_INDEX, INFINITE, colour, rocks);
	// Since the spec assumes that reach < height of the wall, we can check
	// the number of rocks on wall to avoid excess operations
	if (numColoured == 0) {
		free(rocks);
		return 0;
	}
	int *pred = initialiseIntArray(WallNumRocks(w), INVALID_INDEX);

	Queue q = QueueNew();
	for (int i = 0; i < numColoured; i++) {
		// All rocks at most r units above ground are valid starting points
		if (rocks[i].row <= reach) {
			pred[i] = i;
			int *j = initialiseIntPtr(i);
			QueueEnqueue(q, j);
		}
	}
	// bfs search. shortest path is the first solution calculated
	int last = INVALID_INDEX;
	while (QueueSize(q) != 0) {
		int *i = QueueDequeue(q);
		if (WallHeight(w) - rocks[*i].row <= reach) {
			last = *i;
			free(i);
			break;
		}
		for (int j = 0; j < numColoured; j++) {
			if (*i != j && distance(rocks[*i], rocks[j]) <= reach 
				&& pred[j] == INVALID_INDEX) {
				// All reachable adjacent rocks are added to the queue
				pred[j] = *i;
				int *k = initialiseIntPtr(j);
				QueueEnqueue(q, k);
			}
		}
		free(i);
	}

	int solLen = constructPath(w, solution, pred, rocks, last, reach);
	free(pred);
	free(rocks);
	QueueFree(q);
	return solLen;
}

// Initialises an int array of size numElements and returns it
// All values are set to defaultValue
static int *initialiseIntArray(int numElements, int defaultValue) {
	int *new = malloc(numElements * sizeof(int));
	if (new == NULL) {
		perror("malloc");
		exit(EXIT_FAILURE);
	}

	for (int i = 0; i < numElements; i++) {
		new[i] = defaultValue;
	}

	return new;
}

// Initialises an int pointer, sets its value and returns the pointer
static int *initialiseIntPtr(int value) {
	int *new = malloc(sizeof(int));
	if (new == NULL) {
		perror("malloc");
		exit(EXIT_FAILURE);
	}
	*new = value;
	return new;
}

// Calculates and returns the straight line distance between 2 rocks
static double distance(struct rock rock1, struct rock rock2) {
	int dRow = rock1.row - rock2.row;
	int dCol = rock1.col - rock2.col;
	return sqrt(dRow * dRow + dCol * dCol);
}

// Fills the solution array with the solution rock sequence
// Returns number of rocks in the array
static int constructPath(Wall w, struct rock *solution, int *pred, 
	struct rock *rocks, int last, int reach) {
	// If last index is invalid, no solution found
	if (last == INVALID_INDEX) return 0;

	int rocksClimbed = 0;
	int i = last;
	struct rock *temp = mallocRocksArray(WallNumRocks(w));

	// Adds solution to temp in reverse order
	while (pred[i] != i) {
		temp[rocksClimbed] = rocks[i];
		rocksClimbed++;
		i = pred[i];
	}

	// This is to add the first rock (that the climber climbed) 
	// into the temp array
	temp[rocksClimbed] = rocks[i];
	rocksClimbed++;

	// Reverses the order so that the solution goes from start -> finish
	int j = rocksClimbed - 1;
	for (int k = 0; k < rocksClimbed; k++) {
		solution[j] = temp[k];
		j--;
	}
	free(temp);
	return rocksClimbed;
}

struct path findMinEnergyPath(Wall w, int reach, int energyCosts[NUM_COLOURS]) {
	// It is assumed that reach < wallHeight, so if there's no rocks
	// on the wall then no solution exists
	if (WallNumRocks(w) == 0) {
		struct path p = {0, NULL};
		return p;
	}

	struct rock *rocks = mallocRocksArray(WallNumRocks(w));
	WallGetAllRocks(w, rocks);
	struct rock *sol = mallocRocksArray(WallNumRocks(w));

	int solLen = dijkstra(w, reach, sol, rocks, energyCosts);

	free(rocks);

	struct path p;
	p.numRocks = solLen;
	if (p.numRocks == 0) {
		// No rocks climbed -> no solution (see above for reasoning)
		free(sol);
		p.rocks = NULL;
	} else {
		p.rocks = sol;
	}
	return p;
}

// Uses Dijkstra's Algorithm to find the min energy path
// Returns number of rocks in the sol array
// Rough structure based on Dijkstra's Algorithm pseudocode from W7L1 slides:
// https://cgi.cse.unsw.edu.au/~cs2521/25T3/lectures/slides/week07lec01-dijkstras-algorithm.pdf
static int dijkstra(Wall w, int reach, struct rock *sol, struct rock *rocks, 
	int energyCosts[NUM_COLOURS]) {
	// Visited array makes sure that rocks aren't visited multiple times
	bool *visited = calloc(WallNumRocks(w), sizeof(bool));
	if (visited == NULL) {
		perror("malloc");
		exit(EXIT_FAILURE);
	}
	int *dist = initialiseIntArray(WallNumRocks(w), INFINITE);
	int *pred = initialiseIntArray(WallNumRocks(w), INVALID_INDEX);
	Pq pq = PqNew();
	for (int i = 0; i < WallNumRocks(w); i++) {
		// All rocks reachable from the ground are valid starting points
		// Weight of 'edges' = energyCost of climbing the rock
		// (this includes cost of climbing its predecessors)
		if (rocks[i].row <= reach) {
			PqInsert(pq, i, energyCosts[rocks[i].colour]);
			dist[i] = energyCosts[rocks[i].colour];
			pred[i] = i;
		}
	}
	int last = INVALID_INDEX;
	while (!PqIsEmpty(pq)) {
		int i = PqDelete(pq);
		// Prevents visiting rocks multiple times
		if (visited[i]) continue;
		visited[i] = true;
		if (WallHeight(w) - rocks[i].row <= reach) {
			// First sol found must be the one with the lowest energy costs
			last = i;
			break;
		}
		for (int j = 0; j < WallNumRocks(w); j++) {
			if (i == j || distance(rocks[i], rocks[j]) > reach) continue;
			int newDist = dist[i] + energyCosts[rocks[j].colour];
			// Only adds shortest edge to the PQ
			if (newDist < dist[j]) {
				pred[j] = i;
				dist[j] = newDist;
				PqInsert(pq, j, newDist);
			}
		}
	}
	int solLen = constructPath(w, sol, pred, rocks, last, reach);
	free(visited);
	free(pred);
	free(dist);
	PqFree(pq);
	return solLen;
}

struct path findMinTurnsPath(Wall w, int reach, int energyCosts[NUM_COLOURS],
                             int maxEnergy) {
	if (WallNumRocks(w) == 0) {
		struct path p = {0, NULL};
		return p;
	}

	struct rock *rocks = mallocRocksArray(WallNumRocks(w));
	WallGetAllRocks(w, rocks);

	struct result *r = initialiseResultPtr(WallNumRocks(w));

	int solLen = minTurnSol(w, reach, r, rocks, energyCosts, maxEnergy);

	free(rocks);

	// Since we no longer need r->capacity or r, 
	// we keep r->sol as sol and free everything else
	struct rock *sol = r->sol;
	free(r);

	struct path p;
	p.numRocks = solLen;
	p.rocks = sol;

	// For Task 4, p.numRocks == INFINITE if minTurnSol can't find a solution
	if (p.numRocks == INFINITE) {
		p.numRocks = 0;
		p.rocks = NULL;
		free(sol);
	}
	return p;
}

// Mallocs, initialises and returns a result pointer
static struct result *initialiseResultPtr(int capacity) {
	struct result *r = malloc(sizeof(struct result));
	if (r == NULL) {
		perror("malloc");
		exit(EXIT_FAILURE);
	}

	r->sol = mallocRocksArray(capacity);
	// This is the capacity of the r->sol array
	r->capacity = capacity;
	return r;
}

// Uses bfs to calculate the min turn path and 
// returns the number of turns taken
// Rough structure based on W5L1 BFS pseudocode from lecture slides:
// https://cgi.cse.unsw.edu.au/~cs2521/25T3/lectures/slides/week05lec01-graph-traversal.pdf
static int minTurnSol(Wall w, int reach, struct result *r, 
	struct rock *rocks, int energyCosts[NUM_COLOURS], int maxEnergy) {
	int *pred = initialiseIntArray(WallNumRocks(w), INVALID_INDEX);
	// Used to make sure climber doesn't rest on a rock multiple times
	bool *rests = calloc(WallNumRocks(w), sizeof(bool));
	if (rests == NULL) {
		perror("malloc");
		exit(EXIT_FAILURE);
	}
	Queue q = QueueNew();
	for (int i = 0; i < WallNumRocks(w); i++) {
		// Enqueue all reachable starting rocks
		if (rocks[i].row <= reach) {
			pred[i] = i;
			int energyLeft = maxEnergy - energyCosts[rocks[i].colour];
			queueEnqueueStatus(q, i, energyLeft, false);
		}
	}

	int solLen = INFINITE;
	while (QueueSize(q) != 0) {
		struct status *s = QueueDequeue(q);
		// If a sol is found, it is compared to the best sol found so far
		if (WallHeight(w) - rocks[s->ind].row <= reach) {
			solLen = compareSol(w, r, solLen, pred, rocks, 
				s->ind, energyCosts, reach, maxEnergy);
		}
		for (int j = 0; j < WallNumRocks(w); j++) {
			// Enqueues all reachable rocks that the climber can climb
			if (s->ind != j && distance(rocks[s->ind], rocks[j]) <= reach &&
				pred[j] == INVALID_INDEX && 
				s->energyLeft >= energyCosts[rocks[j].colour]) {
				pred[j] = s->ind;
				int energyLeft = s->energyLeft - energyCosts[rocks[j].colour];
				queueEnqueueStatus(q, j, energyLeft, false);
			}
		}
		// If the climber hasn't rested on the rock b4, 
		// enqueue rock as a rest turn
		if (!rests[s->ind]) {
			queueEnqueueStatus(q, s->ind, maxEnergy, true);
			rests[s->ind] = true;
		}
		free(s);
	}
	QueueFree(q);
	free(pred);
	free(rests);
	return solLen;
}

// Enqueues a status struct into the queue array
static void queueEnqueueStatus(Queue q, int ind, int energyLeft, bool rested) {
	struct status *s = malloc(sizeof(struct status));
	if (s == NULL) {
		perror("malloc");
		exit(EXIT_FAILURE);
	}
	s->ind = ind;
	s->energyLeft = energyLeft;
	s->rested = rested;
	QueueEnqueue(q, s);
}

// Compares the existing best sol (in *sol) with a newfound sol (in *alt)
// Returns the number of turns taken by the better sol
static int compareSol(Wall w, struct result *r, int solLen, int *pred, 
	struct rock *rocks, int last, int energyCosts[NUM_COLOURS], int reach, 
	int maxEnergy) {
	// Places newfound sol in a result pointer (*alt)
	struct result *alt = initialiseResultPtr(WallNumRocks(w));

	int newLen = constructSol(w, alt, pred, rocks, last, reach, maxEnergy, 
		energyCosts);

	// If alt takes less turns than sol, replace sol with alt
	if (newLen < solLen) {
		copyResult(r, alt->sol, newLen);
		free(alt->sol);
		free(alt);
		return newLen;
	} 
	// If same number of turns, check amount of energy left
	if (newLen == solLen) {
		pickBetterSol(r, alt, solLen, maxEnergy, energyCosts);
	}

	free(alt->sol);
	free(alt);
	return solLen;
}

// Constructs a solution using the pred array and returns number of turns taken
static int constructSol(Wall w, struct result *r, int *pred, 
	struct rock *rocks, int last, int reach, int maxEnergy, 
	int energyCosts[NUM_COLOURS]) {
	// if no last index -> no sol found
	if (last == INVALID_INDEX) return INFINITE;
	
	int rocksClimbed = 0;
	int i = last;
	struct result *temp = initialiseResultPtr(WallNumRocks(w));
	// Adds solution to temp in reverse order
	while (pred[i] != i) {
		rocksClimbed = appendRock(temp, rocks[i], rocksClimbed);
		i = pred[i];
	}

	// Adds the starting rock to the temp array
	rocksClimbed = appendRock(temp, rocks[i], rocksClimbed);

	i = rocksClimbed - 1;
	int turns = 0;
	int energyLeft = maxEnergy;
	struct rock prev = {INVALID_INDEX, INVALID_INDEX, NONE};
	// If climber can't reach starting rock with maxEnergy, no sol exists
	if (energyLeft < energyCosts[temp->sol[i].colour]) {
		free(temp->sol);
		free(temp);
		return INFINITE;
	}
	// Copies temp into sol in reverse order so that sol is in correct order
	while (i >= 0) {
		// Adds a duplicate of prev rock if climber doesn't have enough energy
		if (energyLeft < energyCosts[temp->sol[i].colour]) {
			// Only adds prev if it isn't an invalid rock
			if (prev.row != INVALID_INDEX && prev.col != INVALID_INDEX && 
				prev.colour != NONE) {
				turns = appendRock(r, prev, turns);
			}
			energyLeft = maxEnergy;
		}
		energyLeft -= energyCosts[temp->sol[i].colour];
		prev = temp->sol[i];
		// As number of turns can exceed number of rocks on the wall, need to check
		// capacity left in the sol arrays and realloc as needed
		turns = appendRock(r, temp->sol[i--], turns);
	}
	free(temp->sol);
	free(temp);
	return turns;
}

// Appends src to the end of r->sol and returns new solution length
static int appendRock(struct result *r, struct rock src, int solLen) {
	// If not enough capacity, double r->sol size using realloc
	if (solLen + 1 >= r->capacity) {
		r->capacity *= 2;
		r->sol = realloc(r->sol, r->capacity * sizeof(struct rock));
		if (r->sol == NULL) {
			perror("realloc");
			exit(EXIT_FAILURE);
		}
	}
	// Append src to r->sol
	r->sol[solLen] = src;

	return solLen + 1;
}

// Copies the contents of src into the dest array
static void copyResult(struct result *dest, struct rock *src, int newLen) {
	for (int i = 0; i < newLen; i++) appendRock(dest, src[i], i);
}

// Given 2 solutions with same number of turns (solLen), find the solution
// that maximises the climber's remaining energy after they climb the last rock
static void pickBetterSol(struct result *r, struct result *alt, int solLen, 
	int maxEnergy, int energyCosts[NUM_COLOURS]) {
	int solEnergyLeft = maxEnergy;

	struct rock prev;
	prev.row = INVALID_INDEX;
	prev.col = INVALID_INDEX;
	prev.colour = NONE;
	// Calculates energy left when climber reaches top via sol trail
	for (int i = 0; i < solLen; i++) {
		if (!areRocksEqual(prev, r->sol[i])) {
			solEnergyLeft -= energyCosts[r->sol[i].colour];
		} else {
			solEnergyLeft = maxEnergy;
		}
		prev = r->sol[i];
	}

	int newEnergyLeft = maxEnergy;
	prev.row = INVALID_INDEX;
	prev.col = INVALID_INDEX;
	prev.colour = NONE;
	// Calculates energy left when climber reaches top via alt trail
	for (int i = 0; i < solLen; i++) {
		if (!areRocksEqual(prev, alt->sol[i])) {
			newEnergyLeft -= energyCosts[alt->sol[i].colour];
		} else {
			newEnergyLeft = maxEnergy;
		}
		prev = alt->sol[i];
	}

	// If climber has more energy left using alt trail, replace sol with alt
	if (solEnergyLeft < newEnergyLeft) {
		copyResult(r, alt->sol, solLen);
	}
}

// Checks if 2 rocks are equal. Returns true when equal, false otherwise
static bool areRocksEqual(struct rock r1, struct rock r2) {
	return r1.row == r2.row && r1.col == r2.col && r1.colour == r2.colour;
}
