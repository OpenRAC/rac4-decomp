/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/levels.h"
typedef struct Type1 Type1;
typedef struct { u8 prefix[0x10]; s16 f10[8]; s32 f20[8]; } SlotView;
void beam_weapon_set_target_slot(Type1 *, s32, s32, s16);
void beam_weapon_clear_target_slot(u8 *, s32);
/* Copies the values of pvar slot `slot` into another slot, then clears the source slot. */
void beam_weapon_move_target_slot(Type1 *a, s32 b, s32 i) {
    SlotView *p = (SlotView *)*(u8 **)((u8 *)a + 0xAC);
    beam_weapon_set_target_slot(a, b, p->f20[i], p->f10[i]);
    beam_weapon_clear_target_slot((u8 *)a, i);
}
