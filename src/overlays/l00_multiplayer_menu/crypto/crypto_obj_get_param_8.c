/* cflags: @ee296 -O2 -G0 */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l00_multiplayer_menu/crypto_obj_get_param_8.c, with the US names. */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct { s32 contents; s32 length; } ByteRecord;
extern s32 alg_fetch_or_make_entry(s32, ByteRecord **, const char *);
extern char crypto_bytes_param_methods[];

/* Reads an 8-byte record and checks its size. */
s32 crypto_obj_get_param_8(s32 *arg0, s32 arg1) {
    ByteRecord *record;
    s32 result = alg_fetch_or_make_entry(arg1, &record, crypto_bytes_param_methods);
    if (result != 0) {
        return result;
    }
    if (record->length != 8) {
        return 0x21E;
    }
    *arg0 = record->contents;
    return result;
}
