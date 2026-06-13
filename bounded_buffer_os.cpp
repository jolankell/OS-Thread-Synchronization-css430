#include "bounded_buffer_os.h"
#include <iostream>

/* Create an empty, bounded, shared FIFO buffer with n slots */
BoundedBufferOS::BoundedBufferOS( int bufsize ) {
  if ( bufsize <= 0 )
    bufsize = BUFSIZE;
  buf = new int[bufsize];
  n = bufsize;            /* Buffer holds max of n items */
  front = rear = 0;       /* Empty buffer iff front == rear */
  sem_init(&mutex, 0, 1); /* Binary semaphore for locking */
  sem_init(&full, 0, n);  /* Initially, buf has n available slots */
  sem_init(&empty, 0, 0); /* Initially, buf has zero data items */
}

/* Clean up buffer sp */
BoundedBufferOS::~BoundedBufferOS( ) {
  delete buf;
}

/* Insert item onto the rear of shared buffer sp */
void BoundedBufferOS::insert( int item ) {
  sem_wait(&full);  // wait for space to insert into
  sem_wait(&mutex); // acquire lock

  buf[++rear % n] = item; // insert
  
  sem_post(&mutex); // release lock
  sem_post(&empty); // signal there was something added to buffer
}

/* Remove and return the first item from buffer sp */
int BoundedBufferOS::remove( ) {
  int item;
  sem_wait(&empty); // wait for something to be in buffer
  sem_wait(&mutex); // acquire lock

  item = buf[++front % n];  // remove

  sem_post(&mutex); // release lock
  sem_post(&full);  // signal there is a new space to insert into
  return item;
}

