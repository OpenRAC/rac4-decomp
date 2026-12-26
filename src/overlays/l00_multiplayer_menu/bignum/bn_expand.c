/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#define __int128 long long
#define __int64 long
#define __int16 short
#define __int8 char
typedef int bool;
typedef u8 _BYTE; typedef u16 _WORD; typedef u32 _DWORD; typedef u64 _QWORD; typedef unsigned long long _OWORD;
typedef u8 _BOOL1; typedef u16 _BOOL2; typedef u32 _BOOL4; typedef u64 _BOOL8;
void libc_memcpy(int arg0, unsigned int arg1, unsigned int arg2);
int crypto_malloc(unsigned int arg0);
int crypto_free(unsigned int arg0);
int trace_min_site(unsigned int arg0, int arg1, int arg2, int arg3);
extern int bn_expand_trace_count;
extern char str_bn_lib_c[];
/* Grows a bignum's word array to hold at least a2 words, copying the old words. Returns the
   bignum, or 0 if allocation fails or the words are static (flag 2). */
int bn_expand(int bn, int words)
{
  int new_words;
  int new_words_copy;
  _BYTE trace_buffer[16];
  trace_buffer[0] = 0;
  trace_min_site((unsigned int) trace_buffer, (int) str_bn_lib_c, 340, ++bn_expand_trace_count);
  if ((*((int *) (bn + 8))) < words)
  {
    if (((*((_DWORD *) (bn + 16))) & 2L) == 0)
    {
      new_words = crypto_malloc(8 * (((int) words) + 1));
      new_words_copy = new_words;
      if (!new_words)
      {
        return 0;
      }
      else
      {
        if (*((_DWORD *) bn))
        {
          libc_memcpy(new_words, *((int *) bn), 8 * (*((_DWORD *) (bn + 4))));
          crypto_free(*((int *) bn));
          *((_DWORD *) bn) = new_words_copy;
        }
        else
        {
          *((_DWORD *) bn) = new_words;
        }
        *((_DWORD *) (bn + 8)) = words;
        return bn;
      }
    }
    else
    {
      return 0;
    }
  }
  else
  {
    return bn;
  }
}
