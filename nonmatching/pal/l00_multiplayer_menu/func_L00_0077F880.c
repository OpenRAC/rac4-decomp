/* PAL SCES_532.85 near miss.
 * SIZE 268/272. Both copy loops match. A separate move of the index into the argument register is absent.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0077F880 nonmatching/pal/l00_multiplayer_menu/func_L00_0077F880.c --diff
 */
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"

typedef struct {
    u8 pad0[0x120];
    u8 f120;
    u8 pad121[0x55];
    u8 f176;
    u8 pad177;
    s32 f178;
    s32 f17C;
    u8 *f180;
} State;

extern void *memcpy(void *, const void *, u32);

/* Archive one 0x3C0-byte record, then clear the capture flags. */
void func_L00_0077F880(u8 *arg0) {
    State *st;
    s32 *counter;
    s32 index;

    st = *(State **)((u8 *)D_002234A4 + 0x64);
    if (st->f176 != 0) {
        if (*(s32 *)(arg0 + 0x18) == 0) {
            counter = &st->f17C;
            index = *counter;
            if (index < st->f178) {
                memcpy(st->f180 + index * 0x3C0, arg0, 0x3C0);
                *counter = index + 1;
            }
        }
        if (arg0[0x3BC] != 0) {
            st->f120 = 0;
            st->f176 = 0;
            D_001721E0.f2D6 = 0;
        }
    }
}
