/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct { s32 contents; s32 length; } ByteRecord;
extern s32 alg_fetch_or_make_entry(s32, ByteRecord **, const char *);
extern char crypto_bytes_param_methods[];

/* Reads a 0x18-byte record and checks its size. */
s32 crypto_obj_get_param_0x18(s32 *arg0, s32 arg1) {
    ByteRecord *record;
    s32 result = alg_fetch_or_make_entry(arg1, &record, crypto_bytes_param_methods);
    if (result != 0) {
        return result;
    }
    if (record->length != 0x18) {
        return 0x21E;
    }
    *arg0 = record->contents;
    return result;
}
