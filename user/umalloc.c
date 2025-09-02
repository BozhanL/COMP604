#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/param.h"
#include "kernel/riscv.h"

// Memory allocator by Kernighan and Ritchie,
// The C programming Language, 2nd ed.  Section 8.7.

typedef long Align;

union header {
  struct {
    union header *ptr;
    uint size;
  } s;
  Align x;
};

typedef union header Header;

static Header base;
static Header *freep;

void
free(void *ap)
{
  Header *bp, *p;

  bp = (Header*)ap - 1;
  for(p = freep; !(bp > p && bp < p->s.ptr); p = p->s.ptr)
    if(p >= p->s.ptr && (bp > p || bp < p->s.ptr))
      break;
  if(bp + bp->s.size == p->s.ptr){
    bp->s.size += p->s.ptr->s.size;
    bp->s.ptr = p->s.ptr->s.ptr;
  } else
    bp->s.ptr = p->s.ptr;
  if(p + p->s.size == bp){
    p->s.size += bp->s.size;
    p->s.ptr = bp->s.ptr;
  } else
    p->s.ptr = bp;
  freep = p;
}

static Header*
morecore(uint nu)
{
  char *p;
  Header *hp;

  if(nu < 4096)
    nu = 4096;
  p = sbrk(nu * sizeof(Header));
  if(p == (char*)-1)
    return 0;
  hp = (Header*)p;
  hp->s.size = nu;
  free((void*)(hp + 1));
  return freep;
}

void*
malloc(uint nbytes)
{
  Header *p, *prevp;
  uint nunits;

  nunits = (nbytes + sizeof(Header) - 1)/sizeof(Header) + 1;
  if((prevp = freep) == 0){
    base.s.ptr = freep = prevp = &base;
    base.s.size = 0;
  }
  for(p = prevp->s.ptr; ; prevp = p, p = p->s.ptr){
    if(p->s.size >= nunits){
      if(p->s.size == nunits)
        prevp->s.ptr = p->s.ptr;
      else {
        p->s.size -= nunits;
        p += p->s.size;
        p->s.size = nunits;
      }
      freep = prevp;
      return (void*)(p + 1);
    }
    if(p == freep)
      if((p = morecore(nunits)) == 0)
        return 0;
  }
}

// Bozhan Liang 23209715
// This function is similar to normal malloc,
// except that it is guaranteed to return a page align pointer if success.
// vfree must be call instead of normal free
void *
valloc(uint nbytes)
{
  typedef uint64 uintptr_t;
  // round up the size to full pages,
  // add extra space for alignment and size of pointer to store original pointer
  void *old = malloc(PGROUNDUP(nbytes) + PGSIZE + sizeof(void *));
  if (old == 0)
  {
    return 0;
  }

  // round up to next full page
  void *new_pointer = (void *)PGROUNDUP((uintptr_t)old);
  // if space is not enought for a pointer, use the page next it
  if ((uintptr_t)new_pointer - (uintptr_t)old < sizeof(void *))
  {
    new_pointer = (void *)((uintptr_t)new_pointer + PGSIZE);
  }

  // store the original pointer to the space before the page
  *((void **)new_pointer - 1) = old;
  return new_pointer;
}

// Bozhan Liang 23209715
// only call this function if the pointer is returns from valloc
void vfree(void *ap)
{
  if (ap == 0)
  {
    return;
  }
  // get the original address
  void *p = *((void **)ap - 1);
  free(p);
}
