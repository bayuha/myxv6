// Physical memory allocator, for user processes,
// kernel stacks, page-table pages,
// and pipe buffers. Allocates whole 4096-byte pages.

#include "types.h"
#include "param.h"
#include "memlayout.h"
#include "spinlock.h"
#include "riscv.h"
#include "defs.h"

void freerange(void *pa_start, void *pa_end);

extern char end[]; // first address after kernel.
                   // defined by kernel.ld.

struct run {
  struct run *next;
};

struct {
  struct spinlock lock;
  struct run *freelist;
  int cowcnt;
  char *refpage;
  void *modifyend;
} kmem;



uint64 pagecnt(void *pa_start, void *pa_end)
{
  char *p;
  p = (char*)PGROUNDUP((uint64)pa_start);
  for(; p + PGSIZE <= (char*)pa_end; p += PGSIZE)
    kmem.cowcnt++;
  return kmem.cowcnt;
}



void
kinit()
{
  initlock(&kmem.lock, "kmem");
  kmem.cowcnt = pagecnt(end, (void*)PHYSTOP);
  kmem.refpage = end;

  for(int i = 0;i<kmem.cowcnt;i++){
    kmem.refpage[i] = 0;
  }
  kmem.modifyend =  kmem.refpage+kmem.cowcnt;
  freerange(kmem.modifyend, (void*)PHYSTOP);
}

int pageindex(uint64 pa){
  pa = PGROUNDDOWN(pa);
  return (pa - (uint64)kmem.modifyend)/PGSIZE;
}

void incr(void *pa){
  int index = pageindex((uint64)pa);
  acquire(&kmem.lock);
  kmem.refpage[index]++;
  release(&kmem.lock);
}

void desc(void *pa){
  int index = pageindex((uint64)pa);
  acquire(&kmem.lock);
  kmem.refpage[index]--;
  release(&kmem.lock);
}

void
freerange(void *pa_start, void *pa_end)
{
  char *p;
  p = (char*)PGROUNDUP((uint64)pa_start);
  for(; p + PGSIZE <= (char*)pa_end; p += PGSIZE)
    kfree(p);
}

// Free the page of physical memory pointed at by v,
// which normally should have been returned by a
// call to kalloc().  (The exception is when
// initializing the allocator; see kinit above.)
void
kfree(void *pa)
{
  int index = pageindex((uint64)pa);

  if(kmem.refpage[index] > 1){
    desc(pa);
    return;
  }
 if(kmem.refpage[index] == 1){
    desc(pa);
  }
  struct run *r;

  if(((uint64)pa % PGSIZE) != 0 || (char*)pa < end || (uint64)pa >= PHYSTOP)
    panic("kfree");

  // Fill with junk to catch dangling refs.
  memset(pa, 1, PGSIZE);

  r = (struct run*)pa;

  acquire(&kmem.lock);
  r->next = kmem.freelist;
  kmem.freelist = r;
  release(&kmem.lock);
}

// Allocate one 4096-byte page of physical memory.
// Returns a pointer that the kernel can use.
// Returns 0 if the memory cannot be allocated.
void *
kalloc(void)
{
  struct run *r;

  acquire(&kmem.lock);
  r = kmem.freelist;
  if(r)
    kmem.freelist = r->next;
  release(&kmem.lock);

  if(r){
    memset((char*)r, 5, PGSIZE); // fill with junk
    incr(r);//成功分配才开始引用计数
  }
  return (void*)r;
}
