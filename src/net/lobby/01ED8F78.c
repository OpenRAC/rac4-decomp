/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"

typedef struct { u32 a; u32 b; } Pair;
s32 func_01ED8528(void *);
s32 func_01ED8BF0(void *, Pair);
extern s32 D_00199188[];

// Walks the set bits in cursor's mask at +0xC, calling the D_00199188 handler for each index and clearing its bit after func_01ED8BF0 accepts the result; returns 0 on success, -0x15 on a null cursor or a rejected result.
s32 func_01ED8F78(s32 *cursor)
{
    Pair r;
    s32 id;
    Pair (*fn)(s32, s32, s32);

    if (cursor == NULL) {
fail:
        return -0x15;
    }
    id = func_01ED8528(cursor);
    if (id != 0xFFFF) {
        if (cursor[3] != 0) {
            fn = (Pair (*)(s32, s32, s32))D_00199188[0];
            do {
                r = fn(cursor[1], id, 0);
                if (func_01ED8BF0(cursor, r) == 0) {
                    goto fail;
                }
                cursor[3] = (s32)(cursor[3] & ~(1 << id));
                id = func_01ED8528(cursor);
                if (id == 0xFFFF) {
                    return 0;
                }
            } while (cursor[3] != 0);
        }
    }
    return 0;
}
