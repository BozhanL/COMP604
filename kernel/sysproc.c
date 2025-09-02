#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "proc.h"

uint64
sys_exit(void)
{
  int n;
  if(argint(0, &n) < 0)
    return -1;
  exit(n);
  return 0;  // not reached
}

uint64
sys_getpid(void)
{
  return myproc()->pid;
}

uint64
sys_fork(void)
{
  return fork();
}

uint64
sys_wait(void)
{
  uint64 p;
  if(argaddr(0, &p) < 0)
    return -1;
  return wait(p);
}

uint64
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

uint64
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

uint64
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

// return how many clock tick interrupts have occurred
// since start.
uint64
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}

// Bozhan Liang 23209715
uint64 sys_pageAccess(void)
{
  // Get the three function arguments from the pageAccess() system call
  uint64 usrpage_ptr; // First argument - pointer to user space address
  uint npages;        // Second argument - the number of pages to examine
  uint64 useraddr;    // Third argument - pointer to the bitmap

  // NULL pointer is not allowed
  if (argaddr(0, &usrpage_ptr) < 0 || usrpage_ptr == 0)
  {
    // ptableprint(myproc()->pagetable);
    return -1;
  }

  // npages should be greater than 0 and smaller or equal to 64
  if (argint(1, (int *)&npages) < 0 || npages > 64 || npages <= 0)
  {
    return -1;
  }

  // NULL pointer is not allowed
  if (argaddr(2, &useraddr) < 0 || useraddr == 0)
  {
    return -1;
  }

  struct proc *p = myproc();
  if (p == 0)
  {
    return -1;
  }

  uint bitmap = 0;
  usrpage_ptr = PGROUNDDOWN(usrpage_ptr);
  for (uint64 vitral_address = usrpage_ptr; vitral_address < usrpage_ptr + npages * PGSIZE; vitral_address += PGSIZE)
  {
    pte_t *pte;
    {
      pagetable_t pt = p->pagetable;
      // find level 0 pagetable entry
      for (int level = 2; level >= 0; level--)
      {
        pte = &pt[PX(level, vitral_address)];
        // if pagetable entry is not valid, skip
        if (!(*pte & PTE_V))
        {
          goto next;
        }
        pt = (pagetable_t)PTE2PA(*pte);
      }
    }

    // if it has been accessed before
    if (*pte & PTE_A)
    {
      // set the bitmap
      bitmap |= 1L << ((vitral_address - usrpage_ptr) / PGSIZE);
      // *pte &= ~PTE_A; // reset access bit
    }

  next:
    continue;
  }

  // Return the bitmap pointer to the user program
  return copyout(p->pagetable, useraddr, (char *)&bitmap, sizeof(bitmap));
}
