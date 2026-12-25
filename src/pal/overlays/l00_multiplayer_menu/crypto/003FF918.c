/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct { s32 f0; s32 f4; } Type1;
extern s32 alg_fetch_or_make_entry(s32, Type1 **, const char *);
extern char D_003CCEE0[];

/* Reads a 0x18-byte record and checks its size. */
s32 func_003FF918__pal(s32 *arg0, s32 arg1) {
    Type1 *record;
    s32 result = alg_fetch_or_make_entry(arg1, &record, D_003CCEE0);
    if (result != 0) {
        return result;
    }
    if (record->f4 != 0x18) {
        return 0x21E;
    }
    *arg0 = record->f0;
    return result;
}
