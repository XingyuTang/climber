// PQ Implementation copied from W9L1 code with minor modifications:
// Source:
// https://cgi.cse.unsw.edu.au/~cs2521/25T3/lectures/code/wk9-priority-queues/implementation/solution/Pq.h

#ifndef PQ_H
#define PQ_H

typedef struct pq *Pq;

/** Creates a new, empty pq */
Pq PqNew(void);

/** Frees memory allocated to a pq */
void PqFree(Pq pq);

/** Adds an item with priority to a pq */
void PqInsert(Pq pq, int item, int priority);

/** Deletes and returns the item with the highest priority */
int PqDelete(Pq pq);

/** Returns the item with the highest priority */
int PqPeek(Pq pq);

/** Returns true if the pq is empty, false otherwise */
bool PqIsEmpty(Pq pq);

#endif