// CSE 101 Programming Assignment: Six Degrees of Kevin Bacon
// Name:
// CruzID:
//
// Implement every function declared in queue.h: a queue stored in a circular
// buffer (Section 3). You may add your own helper functions, but mark them static.
#include "queue.h"

// ---------------------------------------------------------------------------
// The queue (Section 3)
// ---------------------------------------------------------------------------

void enqueue(Queue& q, int value) {
    //check if the queue is full
    if (q.count == (int)q.data.size()) {
        int newSize;

        if (q.data.size() == 0) newSize = 8;
        else {
            newSize = q.data.size() * 2;
        }

        //make the new array
        std::vector<int> newQueue(newSize);

        for (int i = 0; i < (int)q.data.size(); i++) {
            newQueue[i] = q.data[(q.front + i) % q.data.size()]; //walk around the circle and copy everything
        }

        q.data = newQueue; q.front = 0; // start front again from zero
    }


    int back = (q.front + q.count) % q.data.size(); //find the correct spot on the circle
    q.data[back] = value;
    q.count++;
}

int dequeue(Queue& q) {
    int v = q.data[q.front];
    q.front = (q.front + 1) % q.data.size();
    q.count--;
    return v;
}

bool isEmpty(const Queue& q) {
    if (q.count <= 0) return true;
    return false;
}

void clearQueue(Queue& q) {
    q.front = q.count = 0;
}

