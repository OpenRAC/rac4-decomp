#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_15.h"
#include "names/levels.h"

extern u8 *moby_array_l15;
extern s32 moby_group_max_l15;
extern s16 *moby_group_lists_l15[];
extern f32 rand_angle(void);
extern f32 math_atan2(f32, f32);
extern void moby_set_state(void *, u8, s32);
extern s32 sound_play_moby(s32, s32, void *);

/* Activate the first state-7 entry at the supplied position, facing the target. */
u8 *control_boss_activate_reserve_moby(s32 unused, s32 owner, s32 index, const vu0_q *pos, const vu0_q *target)
{
    s16 *p = moby_group_lists_l15[index];
    u8 *base;

    if ((index & 0xFF) == 0xFF) goto done;
    if (moby_group_max_l15 < index) goto done;
    if (p == NULL) goto done;
    base = moby_array_l15;
    do {
        u8 *ent = (u8 *)((u32)base + (((u16)*p & 0x7FFFU) << 8));
        if (!ent)
            break;
        if (ent[0x20] == 7) {
            u8 *vars;
            vu0_q from, to;
            f32 x, y;

            ent[0x30] = 0xFF;
            *(u16 *)(ent + 0x32) = 0xFF;
            vars = *(u8 **)(ent + 0xAC);
            *(vu0_q *)(ent + 0x10) = *pos;
            *(f32 *)(ent + 0xF0) = rand_angle();
            from = *(vu0_q *)(ent + 0x10);
            to = *target;
            x = vec_x(to) - vec_x(from);
            y = vec_y(to) - vec_y(from);
            *(f32 *)(ent + 0xF8) = math_atan2(x, y);
            *(u16 *)(ent + 0x34) &= ~0x41;
            *(u16 *)(ent + 0x34) |= *(u16 *)(*(u8 **)(ent + 0x24) + 0x44) & 0x1000;
            *(s32 *)(ent + 0x98) = *(s32 *)(*(u8 **)(ent + 0x24) + 0x10);
            *(u16 *)(ent + 0x34) |= 0x1000;
            moby_set_state(ent, 1, -1);

            *(s32 *)(vars + 0xF0) = owner;
            *(vu0_q *)(vars + 0xE0) = *target;
            *(f32 *)(vars + 0xFC) = 0.8333334f;
            *(f32 *)(vars + 0x110) = 0.41887906f;
            *(f32 *)(vars + 0x114) = 0.104719765f;
            *(s32 *)(vars + 0xF8) = index;
            *(s32 *)(vars + 0x54) = 30;
            *(f32 *)(vars + 0x50) = 30.0f;
            *(f32 *)(ent + 0x70) = *(f32 *)(*(u8 **)(ent + 0x24) + 0x24) * 1.5f;
            *(s32 *)(vars + 0x128) = sound_play_moby(2, 4, ent);
            return ent;
        }
        ++p;
        if ((index & 0xFF) == 0xFF) break;
        if (moby_group_max_l15 < index) goto done;
        if (!p) goto done;
    } while (p[-1] >= 0 || p == moby_group_lists_l15[index]);
done:
    return NULL;
}
