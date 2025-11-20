#define go ;
#define yield()


#include <stdio.h>
#include <threads.h>

void counter(){
  for (int i=0; i<10; ++i){
    printf("%d\n", i);
    yield();
  }
}

int main(void){
  go(counter());
  go(counter());

  return 0;
}
