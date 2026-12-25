/* cflags: -mvu0-use-vf0-vf4 -G16 */
#include "common.h"
#include "vu0_fixed.h"
#include "names/level_05.h"
#include "names/levels.h"

typedef struct { u8 pad[0x1A4]; u32 pressed; } PadT;
typedef struct Player Player;
typedef struct { u8 pad[0x4C]; s32 (*f4C)(Player *); } PlayerOps;
struct Player {
    u8 pad0[0x14]; PlayerOps *ops;
    u8 pad18[0x266D - 0x18]; u8 isLocal;
    u8 pad266E[0x2F00 - 0x266E]; PadT *pad;
    u8 pad2F04[0x2F10 - 0x2F04]; s32 index;
};
typedef struct { u8 pad[0x2B8]; Player *player; } Seat;
typedef struct {
    u8 pad0[0x270]; s16 zoomed; u8 pad272[6]; Seat *seat; u8 pad27C[4]; u8 cam[0xE0]; u16 flags;
} Vars;
typedef struct {
    u8 pad0[0x10]; vu0_q pos; u8 pad20[0xAC - 0x20]; Vars *vars; u8 padB0[0x10]; vu0_q m[3];
} Obj;
typedef struct { u8 pad[0xA8]; u8 camOption[1]; } Options;
extern Options D_00171D38;
extern vu0_q D_002222B0[1];
vu0_q *D_002222C0 = D_002222B0;
f32 turret_camera_fov_degrees[2] = {63.6f, 30.0f};
extern vu0_q zero_vector[1];
extern void camera_first_person_update(void *, PadT *, vu0_q *, vu0_q *, vu0_q *, s32, s32, f32);
extern void func_L01_00563CF0(void *, s32);
extern void func_0043A118(s32, s32, s32, f32, f32, f32, f32);

static __inline__ vu0_q turn_row(vu0_q v, const vu0_q *m) {
    s32 acc;

    return vu0_turn4_row(v, m[0], m[1], m[2], vu0_unit_r(), acc);
}

static __inline__ void add_to(vu0_q *p, vu0_q v) {
    *p = vu0_add_xyz(*p, v);
}

/* Updates the driver's vehicle camera and field of view; pad bit 4 toggles the zoom. */
void turret_camera_update(Obj *moby, s32 unused) {
    Vars *vars = moby->vars;
    Player *hero = vars->seat->player;
    u8 camOption = D_00171D38.camOption[hero->index];
    vu0_q target;

    if (hero != 0) {
        if (hero->pad->pressed & 4) {
            vars->zoomed ^= 1;
        }
        if (camOption == 0) {
            vars->flags |= 8;
        } else {
            vars->flags &= ~8;
        }
    }
    target = turn_row(*D_002222C0, moby->m);
    add_to(&target, moby->pos);
    camera_first_person_update(vars->cam, hero->pad, &target, zero_vector, &target, camOption, 0, 1.0f);
    if (hero->isLocal) {
        s32 index = vars->seat->player->ops->f4C(vars->seat->player);
        func_L01_00563CF0(vars->cam, index);
        func_0043A118(index, 0, 0, turret_camera_fov_degrees[vars->zoomed] * 0.017453292f, 0.005f, 0.2f, 0.0f);
    }
}
