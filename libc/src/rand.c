#include <stdlib.h>

static unsigned int rand_seed = 5829466u;

void srand(unsigned int seed) { rand_seed = seed; }

int rand(void) {
  rand_seed = 164525u * rand_seed + 101390423u;
  return (int)(rand_seed & 0x7fffffffu);
}
