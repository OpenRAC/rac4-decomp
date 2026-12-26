/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 arguments[8];
    s32 extra_words[10];
    s32 duration_frames;
} TimedEntry;

extern TimedEntry timed_entries[64];

void timed_entry_set(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, const s32 *fields, s32 scale, u32 index) STACK_ARGS;

/* Fills one entry of a table of 64: eight words, ten more copied from an array, and a time of
   scale * 37 + 200 frames, or scale * 37 + 1 when b and c are both 0. An index of 64 or more
   does nothing. */
void timed_entry_set(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, const s32 *extra_words, s32 scale, u32 index) {
    s32 i;

    if (index < 64) {
        timed_entries[index].arguments[0] = a;
        timed_entries[index].arguments[1] = b;
        timed_entries[index].arguments[2] = c;
        timed_entries[index].arguments[3] = d;
        timed_entries[index].arguments[4] = e;
        timed_entries[index].arguments[5] = f;
        timed_entries[index].arguments[6] = g;
        timed_entries[index].arguments[7] = h;
        for (i = 0; i < 10; i++) {
            timed_entries[index].extra_words[i] = extra_words[i];
        }
        timed_entries[index].duration_frames = scale * 37 + 200;
        if (b == 0 && c == 0) {
            timed_entries[index].duration_frames = scale * 37 + 1;
        }
    }
}
