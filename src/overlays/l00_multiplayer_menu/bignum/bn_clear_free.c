/* cflags: @ee29 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memset(void *, s32, s32);
extern void func_004FAD28(s32);

typedef struct {
    s32 words;
    s32 f4;
    s32 capacity;
    s32 fC;
    s32 flags;
} Bignum;

/* Zeroes a bignum's words and struct, then frees the words (unless flag 2 marks them as static)
   and the struct itself (if flag 1 says it was allocated). */
void bn_clear_free(Bignum *bn)
{
  s32 was_allocated;
  if (bn == 0)
  {
    return;
  }
  if (bn->words != 0)
  {
    libc_memset((void *) bn->words, 0, bn->capacity << 3);
    was_allocated = bn->flags & 1;
    if (!(bn->flags & 2))
    {
      func_004FAD28(bn->words);
      was_allocated = bn->flags & 1;
    }
  }
  else
  {
  }
  was_allocated = bn->flags & 1;
  libc_memset(bn, 0, 0x14);
  if (was_allocated != 0)
  {
    func_004FAD28((s32) bn);
  }
}
