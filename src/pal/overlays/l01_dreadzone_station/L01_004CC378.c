#include "common.h"
#include "vu0.h"
#include "pal/player_slots.h"

extern s32 D_0021DE40;
extern void func_L00_00652E40(s32, s32);
extern s32 func_00549010(s32);
extern s32 func_00548018(s32);
extern s16 func_00547E00(u8 *, s32);
extern void *func_00548D28(s32, s32);
extern void func_00547FF8(void *, s32, s32);
extern s32 func_00547F58(void *, s32, s32);

/* FAKEMATCH: the disc saves $s0, which holds the size of the rate (a 32-bit word from abs_asm) and a loop counter, with sq. GCC saves
 * with sq only a register that an insn sets in a 128-bit mode. A 128-bit form of the helper gives the sq, but computes the word in
 * $v0 and copies it (15 words differ); no C form gives both. */
void func_L01_004CC378(u8 *obj) __attribute__((register_precision(s0, 128)));

/* Apply a one-time per-player change, then adjust eligible item counts periodically. */
void func_L01_004CC378(u8 *obj)
{
    s32 *rate = *(s32 **)(obj + 0xAC);
    s32 changed;
    u8 *player;
    s32 i;

    if ((obj[0xBE] ^ 1) & 1) {
        obj[0xBE] |= 1;
        changed = 1;
    } else {
        changed = 0;
    }
    if (changed) {
        u8 *player;
        s32 i;
        for (i = 0, player = D_003660F8[0]; i < PAL_PLAYER_SLOT_COUNT; player = D_003660F8[++i]) {
            if (player) {
                if (*rate > 0)
                    func_L00_00652E40(i, -1);
                else
                    func_L00_00652E40(i, 1);
            }
        }
    }

    for (i = 0, player = D_003660F8[0]; i < PAL_PLAYER_SLOT_COUNT; player = D_003660F8[++i]) {
        if (player) {
            u8 *items = *(u8 **)(player + 0x26E4);
            s32 id;

            for (id = 2; id < 20; id++) {
                if (!func_00549010(id) || func_00548018(id))
                    continue;
                if ((*rate > 0 && func_00547E00(items, id) && *(s32 *)(player + 0x2318) == id) || *rate < 0) {
                    s32 amount = abs_asm(*rate);
                    u8 *record = func_00548D28(id, 0);
                    s32 period = (s32)(amount * 50.0f) / *(s16 *)(record + 0x42);

                    if (D_0021DE40 % period == 0) {
                        if (*rate > 0)
                            func_00547FF8(items, id, 1);
                        else
                            func_00547F58(items, id, 1);
                    }
                }
            }
        }
    }
}
