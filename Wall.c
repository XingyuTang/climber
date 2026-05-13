// COMP2521 25T3 - Assignment 2
// Implementation of the Wall ADT
// Written by Xingyu Tang (z5691921)

#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "Wall.h"

#define INFINITE 2147483647
#define INVALID_INDEX -1

struct tile {
	bool is_rock;
	Colour colour;
};

struct wall {
	// TODO
	struct tile **tiles;
	int height;
	int width;
	int num_rocks;
};

static int compareRocks(const void *ptr1, const void *ptr2);
static char *getColourCode(Colour colour);

double distance(int row1, int col1, int row2, int col2);

/**
 * Creates a new blank wall with the given dimensions
 */
 // https://www.geeksforgeeks.org/c/c-pointer-to-pointer-double-pointer/
Wall WallNew(int height, int width) {
	// TODO
	Wall w = malloc(sizeof(struct wall));
	w->height = height;
	w->width = width;
	w->num_rocks = 0;

	w->tiles = malloc(sizeof(struct tile*) * height);
	if (w->tiles == NULL) {
		perror("malloc");
		exit(EXIT_FAILURE);
	}

	for (int i = 0; i < height; i++) {
		w->tiles[i] = malloc(sizeof(struct tile) * width);
		if (w->tiles[i] == NULL) {
			perror("malloc");
			exit(EXIT_FAILURE);
		}

		for (int j = 0; j < width; j++) {
			w->tiles[i][j].is_rock = false;
			w->tiles[i][j].colour = NONE;
		}
	}

	return w;
}

/**
 * Frees all memory allocated to the wall 
 */
void WallFree(Wall w) {
	// TODO
	for (int i = 0; i < WallHeight(w); i++) {
		free(w->tiles[i]);
	}
	free(w->tiles);
	free(w);
}

/**
 * Returns the height of the wall
 */
int WallHeight(Wall w) {
	// TODO
	return w->height;
}

/**
 * Returns the width of the wall
 */
int WallWidth(Wall w) {
	// TODO
	return w->width;
}

/**
 * Adds a rock to the wall
 * If there is already a rock at the given coordinates, replaces it
 * Assumes that the given row is between 1 and H - 1 (inclusive) and the
 * given column is between 1 and W - 1 (inclusive)
 */
void WallAddRock(Wall w, int row, int col, Colour colour) {
	// TODO
	if (!w->tiles[row][col].is_rock) w->num_rocks++;
	w->tiles[row][col].is_rock = true;
	w->tiles[row][col].colour = colour;
}

/**
 * Returns the number of rocks on the wall
 */
int WallNumRocks(Wall w) {
	// TODO
	return w->num_rocks;
}

/**
 * Returns the colour of the rock at the given coordinates, or NONE if
 * there is no rock at those coordinates.
 */
Colour WallGetRockColour(Wall w, int row, int col) {
	// TODO
	if (w->tiles[row][col].is_rock) return w->tiles[row][col].colour;
	return NONE;
}

/**
 * Stores all rocks on the wall in the given `rocks` array and returns
 * the number of rocks stored. Assumes that the array is at least as
 * large as the number of rocks on the wall.
 */
int WallGetAllRocks(Wall w, struct rock rocks[]) {
	// TODO
	// calls GetRocksInRange with range set to infinite 
	// and indexes set to invalid to reduce code length :P
	return WallGetRocksInRange(w, INVALID_INDEX, INVALID_INDEX, INFINITE, 
		rocks);
}

/**
 * Stores all rocks that are within a distance of `dist` from the given
 * coordinates in the given `rocks` array and returns the number of rocks
 * stored. Assumes that the array is at least as large as the number of
 * rocks on the wall.
 */
int WallGetRocksInRange(Wall w, int row, int col, int dist,
                        struct rock rocks[]) {
	// TODO
	int index = 0;
	int height = WallHeight(w);
	int width = WallWidth(w);

	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			double range = distance(row, col, i, j);
			if (w->tiles[i][j].is_rock && range <= dist) {
				rocks[index].row = i;
				rocks[index].col = j;
				rocks[index].colour = w->tiles[i][j].colour;
				index++;
			}
		}
	}
	return index;
}

double distance(int row1, int col1, int row2, int col2) {
	int d_row = row1 - row2;
	int d_col = col1 - col2;
	double distance = sqrt(d_row * d_row + d_col * d_col);
	return distance;
}

/**
 * Stores all rocks with the colour `colour` that are within a distance
 * of `dist` from the given coordinates in the given `rocks` array and
 * returns the number of rocks stored. Assumes that the array is at
 * least as large as the number of rocks on the wall.
 */
int WallGetColouredRocksInRange(Wall w, int row, int col, int dist,
                                Colour colour, struct rock rocks[]) {
	// TODO
	int index = 0;
	int height = WallHeight(w);
	int width = WallWidth(w);

	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			double range = distance(row, col, i, j);
			if (w->tiles[i][j].is_rock && range <= dist &&
				w->tiles[i][j].colour == colour) {
				rocks[index].row = i;
				rocks[index].col = j;
				rocks[index].colour = w->tiles[i][j].colour;
				index++;
			}
		}
	}
	return index;
}

////////////////////////////////////////////////////////////////////////

/**
 * Prints the wall
 * NOTE: DO NOT MODIFY THIS FUNCTION! This function will work once
 *       WallGetAllRocks and all the functions above it work.
 */
void WallPrint(Wall w) {
	int height = WallHeight(w);
	int width = WallWidth(w);
	int numRocks = WallNumRocks(w);
	struct rock *rocks = malloc(numRocks * sizeof(struct rock));
	WallGetAllRocks(w, rocks);
	qsort(rocks, numRocks, sizeof(struct rock), compareRocks);

	int i = 0;
	for (int y = height; y >= 0; y--) {
		for (int x = 0; x <= width; x++) {
			if ((y == 0 || y == height) && (x == 0 || x % 5 == 0)) {
				printf("+ ");
			} else if ((x == 0 || x == width) && (y == 0 || y % 5 == 0)) {
				printf("+ ");
			} else if (y == 0 || y == height) {
				printf("- ");
			} else if (x == 0 || x == width) {
				printf("| ");
			} else if (i < numRocks && y == rocks[i].row && x == rocks[i].col) {
				char *colourCode = getColourCode(rocks[i].colour);
				printf("%so %s", colourCode, RESET);
				i++;
			} else {
				printf("\u00B7 ");
			}
		}
		printf("\n");
	}

	free(rocks);
}

static int compareRocks(const void *ptr1, const void *ptr2) {
	struct rock *r1 = (struct rock *)ptr1;
	struct rock *r2 = (struct rock *)ptr2;
	if (r1->row != r2->row) {
		return r2->row - r1->row;
	} else {
		return r1->col - r2->col;
	}
}

static char *getColourCode(Colour colour) {
	switch (colour) {
		case GREEN: return "\x1B[32m";
		case TEAL:  return "\x1B[96m";
		case PINK:  return "\x1B[95m";
		case RED:   return "\x1B[91m";
		default:    return "\x1B[0m";
	}
}

