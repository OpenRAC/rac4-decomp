/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

extern s32 dnas_offset_not_listed_b(s32, s32, s32);

// XOR each word from p up to end with a key, where the callee says the word is in range.
s32 func_003FC8B8__pal(s32 p, s32 end, s32 base, s32 a3, s32 a4) {
    for (; p < end; p += 4) {
        if (dnas_offset_not_listed_b(p - base, a3, a4) > 0) {
            *(s32 *)p = *(s32 *)p ^ 0xA95128C3;
        }
    }
    return 0;
}
