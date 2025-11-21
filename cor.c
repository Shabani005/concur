#include <stdint.h>
#include <stdlib.h>

typedef struct {
  uint64_t rsp, rbx, rbp, r12, r13, r14, r15, rip;
} cor_Context;

typedef struct cor_Handle {
  void* arg;
  void* stack;
  size_t stack_size;
  int finished;
  cor_Context ctx;
  void (*entry)(void*);
  struct cor_Handle *prev;
  struct cor_Handle *next;
} cor_Handle;

typedef struct {
  cor_Handle *main;
  cor_Handle *curr;
  cor_Handle *head;
  int active;
} cor_Scheduler;

static struct { cor_Scheduler sch; } cor_static;

void cor_switch(cor_Context *from, cor_Context *to); // must be implemented in asm

static cor_Handle *cor_create(void (*fn)(void*), void* arg, size_t stack_size){
}

#define go(fn) go_fn(fn, NULL, 4096 * 1024)

void cor_yield();

void  go_fn(void (*fn)(void*), void* arg, size_t stack_size){
  cor_create(fn, arg, stack_size);
}
