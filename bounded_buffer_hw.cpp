#include "bounded_buffer_hw.h"
#include <iostream>

/* Create an empty, bounded, shared FIFO buffer with n slots */
BoundedBufferHW::BoundedBufferHW( int bufsize ) {
  if ( bufsize <= 0 )
    bufsize = BUFSIZE;
  buf = new int[bufsize];
  n = bufsize;              /* Buffer holds max of n items */
  front = rear = 0;         /* Empty buffer iff front == rear */
  sem_m.init(&mutex, 0, 1); /* Binary semaphore for locking */
  sem_f.init(&full, 0, n);  /* Initially, buf has n available slots */
  sem_e.init(&empty, 0, 0); /* Initially, buf has zero data items */
}

/* Clean up buffer sp */
BoundedBufferHW::~BoundedBufferHW( ) {
  delete buf;
}

/* Insert item onto the rear of shared buffer sp */
void BoundedBufferHW::insert( int item ) {
  sem_f.wait(&full);  // wait until there is space to insert into
  sem_m.wait(&mutex); // acquire lock

  // I would prefer to just use [rear] and increment it after
  // but specification said to use this way -> starts at index 1
  buf[++rear % n] = item;   // insertion

  //buf[rear++ % n] = item; 
  // if this was used like it says in the .h it would insert 
  // into index 0 on the first insert and the remove would try
  // to access it at index 1

  sem_m.post(&mutex); // release lock
  sem_e.post(&empty);  // signal there is a new item available
}

/* Remove and return the first item from buffer sp */
int BoundedBufferHW::remove( ) {
  int item;
  sem_e.wait(&empty);  // wait until there is a item to remvoe
  sem_m.wait(&mutex);  // acquire lock

  item = buf[++front % n];  // extraction

  sem_m.post(&mutex);  // release lock
  sem_f.post(&full);   // signal there is a empty space to insert into
  return item;
}

