// PQ Implementation copied from W9L1 code with some modifications
// Code was modified to change heap from a max binary heap to a min binary heap
// Source:
// https://cgi.cse.unsw.edu.au/~cs2521/25T3/lectures/code/wk9-priority-queues/implementation/solution/PqHeap.c

// NOTE: The lower the priority value, the higher the "priority"

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>

#include "Pq.h"

#define INITIAL_CAPACITY 8

struct pq {
	struct pqItem *items;
	int numItems;
	int capacity;
};

struct pqItem {
	int item;
	int priority;
};

static void resize(Pq pq);
static void fixUp(struct pqItem *items, int i);
static void swap(struct pqItem *items, int i, int j);
static void fixDown(struct pqItem *items, int i, int N);

/** Creates a new, empty pq */
Pq PqNew(void) {
	Pq pq = malloc(sizeof(struct pq));
	if (pq == NULL) {
		fprintf(stderr, "error: out of memory\n");
		exit(EXIT_FAILURE);
	}

	pq->numItems = 0;
	pq->capacity = INITIAL_CAPACITY;
	pq->items = malloc((pq->capacity + 1) * sizeof(struct pqItem));

	return pq;
}

/** Frees memory allocated to a pq */
void PqFree(Pq pq) {
	free(pq->items);
	free(pq);
}

/** Adds an item with priority to a pq */
void PqInsert(Pq pq, int item, int priority) {
	if (pq->numItems == pq->capacity) {
		resize(pq);
	}

	pq->numItems++;
    struct pqItem element;
    element.item = item;
    element.priority = priority;
	pq->items[pq->numItems] = element;

	fixUp(pq->items, pq->numItems);
}


static void fixUp(struct pqItem *items, int i) {
	while (i > 1 && items[i].priority < items[i / 2].priority) {
		swap(items, i, i / 2);
		i = i / 2;
	}
}

static void swap(struct pqItem *items, int i, int j) {
	struct pqItem tmp = items[i];
	items[i] = items[j];
	items[j] = tmp;
}

static void resize(Pq pq) {
	pq->capacity *= 2;
	pq->items = realloc(pq->items, (pq->capacity + 1) * sizeof(struct pqItem));
	if (pq->items == NULL) {
		fprintf(stderr, "error: out of memory\n");
		exit(EXIT_FAILURE);
	}
}

/** Deletes and returns the item with the highest priority */
int PqDelete(Pq pq) {
	if (pq->numItems == 0) {
		fprintf(stderr, "error: pq is empty\n");
		exit(EXIT_FAILURE);
	}

	int item = pq->items[1].item;
	pq->items[1] = pq->items[pq->numItems];
	pq->numItems--;
	fixDown(pq->items, 1, pq->numItems);
	return item;
}

static void fixDown(struct pqItem *items, int i, int N) {
	while (2 * i <= N) {
		int j = 2 * i;
		if (j < N && items[j + 1].priority < items[j].priority) {
			j++;
		}
		if (items[i].priority <= items[j].priority) {
			break;
		}
		swap(items, i, j);
		i = j;
	}
}

/** Returns the item with the highest priority */
int PqPeek(Pq pq) {
	if (pq->numItems == 0) {
		fprintf(stderr, "error: pq is empty\n");
		exit(EXIT_FAILURE);
	}

	return pq->items[1].item;
}

/** Returns true if the pq is empty, false otherwise */
bool PqIsEmpty(Pq pq) {
    if (pq->numItems == 0) return true;
    return false;
}