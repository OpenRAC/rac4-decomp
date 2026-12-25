/* cflags: -O2 -G0 -fno-strict-aliasing @ee296 @eeas */
/* C adapted from OpenRAC/rac3-decomp func_L39_0050DB28. */
#include "common.h"
#include "names/pal/game.h"

extern char *func_00403330(char *, char *, s32);
typedef struct S { char *buf; s32 len; } S;
typedef struct T { s32 pad0; S *s; } T;
extern char *lib_malloc(s32);

/* Stores a copy of c bytes from b in the empty output buffer of a. Returns 0x804 when the buffer
   is already set and 0x803 when allocation fails. */
s32 func_0040B6A8__pal(T *holder, char *data, s32 length)
{
    S *output;
    char *copy;
    if (holder->s->buf != 0)
        return 0x804;
    copy = lib_malloc(length);
    holder->s->buf = copy;
    if (copy == 0)
        return 0x803;
    output = holder->s;
    output->len = length;
    func_00403330(output->buf, data, length);
    return 0;
}
