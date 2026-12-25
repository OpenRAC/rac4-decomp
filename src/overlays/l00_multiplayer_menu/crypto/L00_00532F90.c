/* cflags: @ee296 -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l00_multiplayer_menu/L00_00533490.c, with the US names. */
#include "common.h"
#include "names/game.h"

typedef struct { s32 f0; s32 f4; } Type1;
extern s32 alg_fetch_or_make_entry(s32, Type1 **, const char *);
extern char D_004A2FC8[];

/* Reads an 8-byte record and checks its size. */
s32 func_L00_00532F90(s32 *arg0, s32 arg1) {
    Type1 *record;
    s32 result = alg_fetch_or_make_entry(arg1, &record, D_004A2FC8);
    if (result != 0) {
        return result;
    }
    if (record->f4 != 8) {
        return 0x21E;
    }
    *arg0 = record->f0;
    return result;
}
