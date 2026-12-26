/* cflags: @ee296 -O2 -G0 -fno-schedule-insns */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    s32 f0;
    s32 f4;
} Pair;

typedef struct {
    char *operations;
    Pair *output;
} Holder;

extern char codec_output_sink_callbacks[];

/* Attaches the two-word output to the holder, empties it and sets the holder's callbacks to
   `codec_output_sink_callbacks`. */
void codec_output_sink_init(Holder *holder, Pair *output)
{
    holder->output = output;
    output->f4 = 0;
    output->f0 = 0;
    holder->operations = codec_output_sink_callbacks;
}
