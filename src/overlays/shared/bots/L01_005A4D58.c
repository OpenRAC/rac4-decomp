/* cflags: @ee29 -O2 -G0 -Wuninitialized */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/bots/L01_005A90D0.c, with the US names. */
#include "common.h"
#include "names/level_01.h"

typedef struct {
    s32 fields[4];
    s32 value;
    s32 reserved;
} Entry;
extern Entry squad_commands[];

/* Returns the word at +0x10 of the first queued squad command whose target is key, or 0. */
s32 func_L01_005A4D58(s32 target)
{
    s32 i = 0;
    do {
        if (squad_commands[i].fields[1] == target) {
            return squad_commands[i].value;
        }
        i++;
    } while (i < 8);
    return 0;
}
