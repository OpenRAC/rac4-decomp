/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

extern u8 D_L01_002239D0;
extern u8 *class_vtable_get(s32, s32, s32);
extern void moby_joint_world_position(u8 *, s32, u8 *);
extern f32 rand_angle(void);
extern vu0_q vector_level_from_angle(u8 *, f32, f32);
extern void thrown_bomb_launch(s32, u8 *, u8 *, s32, f32);
extern void moby_fade_out_anim_layer(u8 *, s32, s32);
extern s32 sound_play_moby(s32, s32, u8 *);
extern s32 encounter_refund_reinforcement(u8 *);
extern s32 spawn_link_release_order(s32, u8 *);
extern void spawn_link_clear(u8 *);
extern void moby_unit_disable(u8 *);
extern s32 moby_pool_release(u8 *);
extern void moby_set_state(u8 *, s32, s32);
extern void moby_delete(u8 *);

/* Finishes a destroyed trooper: throws its weapon, hides the attached pieces and plays a sound,
   then either returns it to the waiting state (returns 0) or deletes it (returns 1). */
s32 trooper_die(u8 *moby) {
    u8 scratch[0x20] __attribute__((aligned(16)));
    s32 value1;
    s32 value2;
    u8 *pvars;
    u8 *ptr4;
    s32 value5;
    s32 value6;
    f32 scalar7;
    vu0_q vec8;
    s32 value9;
    s32 value10;
    s32 value11;

    pvars = *(u8 **)(moby + 0xAC);
    ptr4 = class_vtable_get(0x20ED, 18, 8);
    if (ptr4 != 0) {
        ((void (*)(void))*(s32 *)(ptr4 + 0x4))();
        value5 = *(s32 *)(pvars + 0x4C8);
        value1 = value5;
    } else {
        value6 = *(s32 *)(pvars + 0x4C8);
        value1 = value6;
    }
    if (value1 != 0) {
        moby_joint_world_position(moby, 3, scratch);
        scalar7 = rand_angle();
        vec8 = vector_level_from_angle(((u8 *)&D_L01_002239D0), 0.0833333358f, scalar7);
        *(vu0_q *)(scratch + 0x10) = vec8;
        *(vu0_q *)(scratch + 0x10) = vu0_set_z(vu0_from_quad(vec8), vu0_scalar(0x3D088889));
        thrown_bomb_launch(*(s32 *)(pvars + 0x4C8), scratch, (scratch + 0x10), 1, (f32)(*(u8 *)(pvars + 0x351)));
        *(s32 *)(pvars + 0x4C8) = 0;
    }
    value9 = *(s32 *)(pvars + 0x4C0);
    if (value9 != 0) {
        moby_fade_out_anim_layer(moby, value9, 5);
    }
    value10 = *(s32 *)(pvars + 0x4C4);
    if (value10 != 0) {
        moby_fade_out_anim_layer(moby, value10, 5);
    }
    sound_play_moby(12, 0, moby);
    *(f32 *)(moby + 0x70) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    encounter_refund_reinforcement(moby);
    value11 = *(s32 *)(pvars + 0x324);
    if (value11 != 0) {
        if (*(s32 *)(pvars + 0x320) != 0) {
            spawn_link_release_order(value11, moby);
        }
    }
    spawn_link_clear(moby);
    moby_unit_disable(moby);
    if (*(u8 *)(pvars + 0x460) == 0) {
        *(u8 *)(pvars + 0x48B) = 0;
        moby_pool_release(moby);
        moby_set_state(moby, 16, -1);
        value2 = 0;
    } else {
        moby_delete(moby);
        value2 = 1;
    }
    return value2;
}
