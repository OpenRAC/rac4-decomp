/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 f0[8];
    s32 f20[10];
    s32 f48;
} Type1;

extern Type1 timed_entries[64];

void func_00446EC0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, const s32 *fields, s32 scale, u32 index) STACK_ARGS;

/* Fills one entry of a table of 64: eight words, ten more copied from an array, and a time of
   scale * 37 + 200 frames, or scale * 37 + 1 when b and c are both 0. An index of 64 or more
   does nothing. */
void func_00446EC0(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, const s32 *extra_words, s32 scale, u32 index) {
    s32 i;

    if (index < 64) {
        timed_entries[index].f0[0] = a;
        timed_entries[index].f0[1] = b;
        timed_entries[index].f0[2] = c;
        timed_entries[index].f0[3] = d;
        timed_entries[index].f0[4] = e;
        timed_entries[index].f0[5] = f;
        timed_entries[index].f0[6] = g;
        timed_entries[index].f0[7] = h;
        for (i = 0; i < 10; i++) {
            timed_entries[index].f20[i] = extra_words[i];
        }
        timed_entries[index].f48 = scale * 37 + 200;
        if (b == 0 && c == 0) {
            timed_entries[index].f48 = scale * 37 + 1;
        }
    }
}
