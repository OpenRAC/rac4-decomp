#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad[0x3C];
    u8 *f3C;
    u8 pad40[0];
} Slot4B2738;
extern Slot4B2738 hit_records[];
extern s32 func_L01_004B3D18(void *);
extern s32 func_L01_004B3C90(void *);
extern s32 func_L01_004B2D40(void *);
extern void func_L01_004B3CC8(void *);
extern u8 *moby_damage_get(u8 *, s32, s32);
extern s32 moby_handle_hit(void *);
extern s32 sound_play_moby(s32, s32, void *);
extern void moby_update_tint(u8 *, u8 *);
extern void func_0047B320(u8 *, s32, u128, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern u8 func_00483368(void *);
extern void moby_set_state(void *, s32, s32);
extern void func_L00_0061E5D0(u8 *, s32, s32);
extern void func_L01_005A1B38(void *);
extern void func_L00_005F15B8(void *);
extern void func_L01_004B2DC8(void *);
extern s32 func_L01_00593D50(void *, f32, f32, f32);
extern s32 timer_tick_short(s16 *);

/* Updates one object each frame: deaths, hits, the two low-health warning effects and its timers. */
void func_L01_004B2738(u8 *obj)
{
    u8 *vars = *(u8 **)(obj + 0xAC);
    u8 *target;
    u8 *hit;
    f32 before;
    s32 same;

    if (func_L01_004B3D18(obj)) {
        if (vars[0x458] && vars[0x45A] && func_L01_004B3C90(obj)) {
            func_L01_004B2D40(obj);
            func_L01_004B3CC8(obj);
        }
        return;
    }
    target = *(u8 **)(vars + 0x674);
    if (target && (target[0x20] == 0xFE ? 1 : target[0x20] == 0xFD)) {
        *(u8 **)(vars + 0x674) = 0;
    }
    if (obj[0x2C] == 0xFF || (&hit_records[0] + obj[0x2C])->f3C != obj) {
        hit = 0;
    } else {
        hit = moby_damage_get(obj, 0x0FFFFFFF, 0);
    }
    before = *(f32 *)(vars + 0x280);
    moby_handle_hit(obj);
    if (before != *(f32 *)(vars + 0x280) && *(f32 *)(vars + 0x280) > 0.0f) {
        same = 0;
        if (hit && hit[0x28] == 9 && *(s32 *)(hit + 0x20)) {
            same = *(s32 *)(vars + 0x674) == *(s32 *)(hit + 0x20);
            *(s32 *)(vars + 0x674) = *(s32 *)(hit + 0x20);
        } else {
            *(s32 *)(vars + 0x674) = 0;
        }
        if (!same) {
            sound_play_moby(0x19, 0, obj);
            sound_play_moby(0x23, 0, obj);
        }
    }
    moby_update_tint(obj, NULL);
    if (*(f32 *)(vars + 0x280) < *(s32 *)(vars + 0x284) * 0.5f && (*(u16 *)(obj + 0x74) & 3)) {
        /* FAKEMATCH: one variable for the new flags and then for the kind of the effect; the block below has the plain form. It makes
         * the 3 depend on the store of the flags, so sched1 keeps that store in front of it, as on the disc. */
        s32 value;

        *(u16 *)(obj + 0x74) &= ~3;
        value = *(u16 *)(obj + 0x74) | 0x18;
        *(u16 *)(obj + 0x74) = value;
        value = 3;
        func_0047B320(obj, value, 0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
    }
    if (*(f32 *)(vars + 0x280) < *(s32 *)(vars + 0x284) * 0.25f && (*(u16 *)(obj + 0x74) & 4)) {
        *(u16 *)(obj + 0x74) &= ~4;
        *(u16 *)(obj + 0x74) |= 0x20;
        func_0047B320(obj, 4, 0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
    }
    if ((u32)(obj[0x69] - 7) > 1 && func_00483368(obj)) {
        *(s32 *)(vars + 0x50) &= ~0x40;
        moby_set_state(obj, 0x19, 7);
    }
    func_L00_0061E5D0(obj, 5, -1);
    func_L01_005A1B38(obj);
    func_L00_005F15B8(obj);
    func_L01_004B2DC8(obj);
    vars[0x482] = 0;
    func_L01_00593D50(obj, 32.0f, -1.0f, 0.0f);
    if (!vars[0x682] && *(s32 *)(vars + 0x140)) {
        *(vu0_q *)(vars + 0x610) = *(vu0_q *)(obj + 0x10);
        vars[0x682] = 1;
    }
    timer_tick_short((s16 *)(vars + 0x67C));
}
