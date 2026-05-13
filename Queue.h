// Queue implementation was copied from W3L1 code with some modifications:
// Source:
// https://cgi.cse.unsw.edu.au/~cs2521/25T3/lectures/code/wk3-adts/queue/Queue.h

#ifndef QUEUE_H
#define QUEUE_H

typedef struct queue *Queue;

typedef void *Item;

/** Create a new, empty Queue */
Queue QueueNew(void);

/** Free memory allocated to a Queue */
void QueueFree(Queue q);

/** Add an item to the end of a Queue */
void QueueEnqueue(Queue q, Item it);

/** Remove an item from the front of a Queue
Assumes that the Queue is not empty */
Item QueueDequeue(Queue q);

/** Get the number of items in a Queue */
int QueueSize(Queue q);

/** Get the item at the front of a Queue
Assumes that the Queue is not empty */
Item QueuePeek(Queue q);

#endif