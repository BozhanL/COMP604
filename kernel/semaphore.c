#include "types.h"
#include "riscv.h"
#include "semaphore.h"
#include "defs.h"

void initsema(struct semaphore *s, int count)
{
  s->value = count;
  initlock(&s->lk, "Counting Semaphore");
}

int downsema(struct semaphore *s)
{
  acquire(&s->lk);
  while (s->value <= 0)
    sleep(s, &s->lk);
  s->value--;
  release(&s->lk);
  return s->value;
}

int upsema(struct semaphore *s)
{
  acquire(&s->lk);
  s->value++;
  wakeup(s);
  release(&s->lk);
  return s->value;
}

// initialize read write semaphore
void initrwsema(struct rwsemaphore *rws)
{
  rws->read = 0;
  rws->write = 0;
  initsema(&rws->write_wait, 1);
  initsema(&rws->lk, 1);
}

// A Reader enters room
// Acquire a read lock, return number of read after acquire
int downreadsema(struct rwsemaphore *rws)
{
  int ret = 0;

  while (1)
  {
    downsema(&rws->write_wait); // Check whether any process wants to write, prevent starvation
    downsema(&rws->lk);         // Get the mutex lock
    upsema(&rws->write_wait);   // Release write wait lock

    if (rws->write > 0) // If there are other process writing(unlikely), check write wait again
    {
      upsema(&rws->lk);
      continue;
    }

    rws->read++;     // Increase the number of read process
    ret = rws->read; // Get current read process number
    upsema(&rws->lk);
    break;
  }
  return ret; // should return the number of readers here
}

// A Reader exits room
// Release a read lock, and return number of read left
int upreadsema(struct rwsemaphore *rws)
{
  int ret = 0;

  downsema(&rws->lk);

  rws->read--;     // Reduce the number of read
  ret = rws->read; // Get remaining reader count

  upsema(&rws->lk);

  return ret; // return the number of readers here
}

// A Writer enters room
// Acquire a write lock
void downwritesema(struct rwsemaphore *rws)
{
  // Telling others that there are write waiting
  downsema(&rws->write_wait);

  while (1)
  {
    downsema(&rws->lk); // Acquire the mutex lock

    if (rws->read > 0) // If there are other read, go back, and loop again
    {
      upsema(&rws->lk);
      continue;
    }

    // When no read left, Increase the number of write
    rws->write++;

    upsema(&rws->lk);
    break;
  }
}

// A writer exits room
// Release a write lock
void upwritesema(struct rwsemaphore *rws)
{
  downsema(&rws->lk);

  rws->write--; // Decrease the number of write

  upsema(&rws->lk);
  upsema(&rws->write_wait); // Release write wait, allowing other to acquire lock
}
