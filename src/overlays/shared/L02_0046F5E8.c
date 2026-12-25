/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
extern char D_002217B8;
/* Returns D_002217B8 and writes its size, 8, to size when index is 0; returns 0 otherwise. */
void *func_L02_0046F5E8(long a1, long index, int *size)
{
  if (index) return 0;
  *size = 8;
  return &D_002217B8;
}
