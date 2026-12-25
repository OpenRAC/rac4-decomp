/* cflags: @ee296 -O2 -G0 -fno-schedule-insns */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 f0;
    s32 f4;
} Pair;

typedef struct {
    char *f0;
    Pair *f4;
} Holder;

extern char D_003CD3E8[];

/* Attaches the two-word output to the holder, empties it and sets the holder's callbacks to
   D_003CD3E8. */
void codec_output_sink_init(Holder *holder, Pair *output)
{
    holder->f4 = output;
    output->f4 = 0;
    output->f0 = 0;
    holder->f0 = D_003CD3E8;
}
