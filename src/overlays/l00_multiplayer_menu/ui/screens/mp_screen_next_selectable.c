#include "common.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 f4;
} Type2;

typedef struct {
    u8 pad0[0xAC];
    s32 fAC;
    Type2 *fB0[96];
    s32 f230;
} Type1;

/* Returns the next selectable widget after `from` (the current selection when -1), wrapping
   around, or -1. */
s32 mp_screen_next_selectable(Type1 *screen, s32 from) {
    s32 result = -1;
    s32 i;
    s32 k;
    s32 slot;

    if (from == -1) {
        from = screen->f230;
    }
    for (i = 0; i < screen->fAC; i++) {
        k = i + 1;
        slot = (from + k) % screen->fAC;
        if (screen->fB0[slot]->f4 >= 4) {
            result = slot;
            break;
        }
    }
    return result;
}
