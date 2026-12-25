#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 text_get(s32);

typedef struct {
    s32 f0;
    s32 f4;
} Type1;

extern Type1 D_0021F530[];
extern s8 D_0021F540[];

/* Formats the name of entry id into buf unless id is one of the excluded kinds; returns buf. */
s8 *func_00496310(s8 *buf, s32 id)
{
    s32 skip;

    switch (id) {
    case 2:
    case 5:
    case 10:
    case 23:
    case 24:
    case 25:
    case 26:
        skip = 0;
        break;
    default:
        skip = 1;
        break;
    }
    if (!skip) {
        libc_sprintf(buf, D_0021F540, text_get(id >= 0 ? D_0021F530[id % 80].f4 : 0));
    }
    return buf;
}
