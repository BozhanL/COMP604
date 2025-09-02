#pragma once
// Header file for semaphore
#include "spinlock.h"

// Generic Counting Semaphore
struct semaphore
{
  int value;
  struct spinlock lk;
};

// Prototype of the three semaphore functions in semaphore.c
void initsema(struct semaphore *, int);
int downsema(struct semaphore *);
int upsema(struct semaphore *);

// Read/Write Semaphore
struct rwsemaphore
{
  int read;                    // number of read
  int write;                   // number of write
  struct semaphore write_wait; // When no write is waiting write_wait=1, must down and then up when increaseing read
  struct semaphore lk;         // mutex lock, must acquire when read or write int value
};

void initrwsema(struct rwsemaphore *);
int downreadsema(struct rwsemaphore *);
int upreadsema(struct rwsemaphore *);
void downwritesema(struct rwsemaphore *);
void upwritesema(struct rwsemaphore *);
