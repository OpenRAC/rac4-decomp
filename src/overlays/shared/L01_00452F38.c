/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "ee_masks.h"

typedef struct {
    u8 pad00[0x26E4];
    u8 *inventory;
    u8 pad26E8[0x2EF0 - 0x26E8];
    s32 source;
    u8 pad2EF4[0x2FB0 - 0x2EF4];
    f32 scale;
} Player;

typedef struct {
    u8 pad00[0x1C];
    Player *player;
} Owner;

typedef struct {
    u8 pad00[0xAC];
    Owner *owner;
} Actor;

/* Slot 15 effect scale, 0.4f in every level. */
extern f32 D_L01_00220990;
/* Returns the slot effect value as a float. */
extern f32 func_00548478(s32, s32, s32, s32);
extern void func_004742B0(u8 *, s32, s32, vu0_q, f32);
extern s16 func_0054A7E0(u8 *, s32);
extern u8 *func_00548D28(s32, s32);
extern s32 func_0054A788(const u8 *, s32, s32);

void func_L01_00452F38(Actor *actor, vu0_q vector, u8 *out)
{
    Owner *owner = actor->owner;
    Player *player = owner->player;
    f32 value;
    s32 extra;

    value = func_00548478((s32)player->inventory, 15, 0, (s32)player->scale);
    func_004742B0(out, player->source, 0x801, vector, value);

    if (func_0054A7E0(owner->player->inventory, 15) == 7)
        *(u32 *)(out + 0x14) = ee_set_flag(*(u32 *)(out + 0x14), 7);
    if (func_0054A7E0(owner->player->inventory, 15) == 8)
        *(u32 *)(out + 0x14) = ee_set_flag(*(u32 *)(out + 0x14), 6);
    if (func_0054A7E0(owner->player->inventory, 15) == 3)
        *(u32 *)(out + 0x14) = ee_set_flag(*(u32 *)(out + 0x14), 23);
    if (func_0054A7E0(owner->player->inventory, 15) == 6)
        *(u32 *)(out + 0x14) = ee_set_flag(*(u32 *)(out + 0x14), 8);
    if (func_0054A7E0(owner->player->inventory, 15) == 5)
        *(u32 *)(out + 0x14) = ee_set_flag(*(u32 *)(out + 0x14), 10);

    out[0x19] = func_00548D28(15, 0)[0x2F];
    extra = func_0054A788(owner->player->inventory, 15, 4);
    if (extra > 0) {
        u8 count = out[0x19];
        vu0_q vec;
        f32 factor;
        *(u32 *)(out + 0x14) |= 0x20;
        vec = *(vu0_q *)out;
        factor = D_L01_00220990;
        out[0x19] = count + extra;
        /* scale xyz by 1 + extra * factor (vector scale) */
        *(vu0_q *)out = vu0_scale_f(vec, (f32)extra * factor + 1.0f);
    }
}
