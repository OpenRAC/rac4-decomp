#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern f32 collision_ground_height(vu0_q, s32, s32, f32, f32);
extern void moby_set_anim_frame(u8 *arg0, s32 arg1, f32 fparg0);
extern f32 point_height_above_surface(vu0_q, u8 *, vu0_q *);
extern void autoaim_table_add_moby(u8 *, s32);
extern u8 *vehicle_state_create(s32, u8 *);
extern void turret_reset_to_body(u8 *);

/* Sets the 25.0 period of a timer and its enable bit. */
static inline void func_L05_timer_init(u8 *timer)
{
    *(f32 *)(timer + 4) = 25.0f;
    *(u32 *)(timer + 8) |= 4;
}

/* Lifts the moby to the ground height, then (once) sets its flags and var defaults and creates its linked object. */
void turret_setup(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    f32 z;
    u8 *obj;

    z = collision_ground_height(*(vu0_q *)(moby + 0x10), 0, 0, 0.5f, 32.0f);
    if (z > 0.0f) {
        /* qmtc2 takes a 64-bit GPR: widen the bits of z to 64 bits. */
        __asm__ __volatile__("lqc2 $vf1, %0\n"
                             "\tqmtc2.ni %1, $vf2\n"
                             "\tvaddx.z $vf1, $vf0, $vf2x\n"
                             "\tsqc2 $vf1, %0"
                             : "+m"(*(vu0_q *)(moby + 0x10))
                             : "r"((s64)*(s32 *)&z)
                             : "vf1", "vf2");
    }
    if (*(u8 **)(vars + 0x278) != NULL) {
        return;
    }
    *(u8 **)vars = vars + 0x90;
    if ((*(u64 *)(moby + 0x30) & 0x104100000000ULL) == 0x4100000000ULL && *(s32 *)(moby + 0x98) == 0) {
        *(u16 *)(moby + 0x34) |= 0x4020;
    } else {
        *(u16 *)(moby + 0x34) |= 0x5020;
    }
    if (*(s32 *)(vars + 0x94) < 2) {
        *(s32 *)(vars + 0x94) = 200;
        *(f32 *)(vars + 0x90) = *(s32 *)(vars + 0x94);
    }
    if (vars[0x98] == 0) {
        vars[0x98] = 5;
    }
    if (vars[0x99] == 0) {
        vars[0x99] = vars[0x98];
    }
    *(f32 *)(vars + 0xA4) = 2.0f;
    vars[0xCC] = 3;
    moby_set_anim_frame(moby, 2, 0.0f);
    point_height_above_surface(*(vu0_q *)(moby + 0x10), moby, (vu0_q *)(moby + 0x10));
    moby[0xBE] &= 0xE7;
    autoaim_table_add_moby(moby, -1);
    obj = vehicle_state_create(0x263E, moby);
    *(u8 **)(vars + 0x278) = obj;
    *(u32 *)(obj + 0x2D8) |= 0x20000000;
    *(s32 *)(vars + 0x148) = 10;
    *(u8 **)(moby + 0x90) = *(u8 **)(vars + 0x278);
    turret_reset_to_body(moby);
    *(s16 *)(vars + 0x14C) = 1;
    *(s16 *)(vars + 0x14E) = 1;
    func_L05_timer_init((u8 *)(vars + 0x120));
    *(u16 *)(moby + 0x36) |= 0x10;
}
