#include "semaphore.h"
#include <iostream>

int Semaphore::init( int *sem, int pshared, int value ) {
  *sem = value;
  return 0;
}

int Semaphore::wait( int *sem ) {
  while(true) {
    while(lock.test_and_set()) {  // while lock == true
      // spin
    }
    if(*sem > 0) {
      (*sem)--; // acquire lock
      lock.clear(); // lock = false;
      break;
    }
    else {
      lock.clear(); // lock = false;
    }
  }
  return 0;
}

int Semaphore::post( int *sem ) {
  while(lock.test_and_set()) {  // while lock == true
    // spin
  }
  (*sem)++; // release lock
  lock.clear(); // lock = false;
  return 0;
}
