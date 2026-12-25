/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern char *libc_strcpy(char *, char *, s32, s32);
extern s32 libc_strlen(u8 *);

/* Strips the directories from a path in place, keeping what follows the last slash or backslash. */
void path_strip_directories(char *path)
{
  s32 length;
  s32 i;
  s32 n;
  s32 ch;
  char *cursor;
  length = libc_strlen((u8 *) path);
  n = 0;
  i = length - 1;
  loop:
  if (n >= length)
  {
    return;
  }

  n++;
  cursor = path + i;
  ch = *cursor;
  i--;
  if (ch == '/')
  {
    goto found;
  }
  if (ch != '\\')
  {
    goto loop;
  }
  found:
  libc_strcpy(path, cursor + 1, n, length);
}
