/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"

extern char *func_0011A9EC(char *, char *, s32, s32);
extern s32 func_0011AB04(u8 *);

/* Scans arg0 backwards for a path separator and calls func_0011A9EC on the path after it. */
void func_01F0BF70(char *arg0)
{
  s32 len;
  s32 i;
  s32 n;
  s32 c;
  char *p;
  len = func_0011AB04((u8 *) arg0);
  n = 0;
  i = len - 1;
  loop:
  if (n >= len)
  {
    return;
  }

  n++;
  p = arg0 + i;
  c = *p;
  i--;
  if (c == '/')
  {
    goto found;
  }
  if (c != '\\')
  {
    goto loop;
  }
  found:
  func_0011A9EC(arg0, p + 1, n, len);
}
