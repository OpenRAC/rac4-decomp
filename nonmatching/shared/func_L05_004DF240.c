/* Not matching yet: BYTES 50/372 (tools/try_func.py func_L05_004DF240 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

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
vu0_q *D_002222C0 = 0;
f32 D_002222E8[2] = {0};
extern vu0_q D_00222950;
extern void func_L00_005C2100(void *, PadT *, vu0_q *, vu0_q *, vu0_q *, s32, s32, f32);
extern void func_L01_00563CF0(void *, s32);
extern void func_0043A118(s32, s32, s32, f32, f32, f32, f32);


/* Updates the driver's vehicle camera and field of view; pad bit 4 toggles the zoom. */
void func_L05_004DF240(Obj *obj) {
    Vars *vars = obj->vars;
    Player *player = vars->seat->player;
    u8 camOption = D_00171D38.camOption[player->index];
    vu0_q target;

    if (player != 0) {
        if (player->pad->pressed & 4) {
            vars->zoomed ^= 1;
        }
        if (camOption == 0) { vars->flags |= 8; } else { vars->flags &= ~8; }
    }
    {
        vu0_q *m = obj->m;
        vu0_q x = m[0];
        vu0_q v = *D_002222C0;
        vu0_q y = m[1];
        vu0_q p;
        s32 d;
        p = obj->pos;
        __asm__("vmulax.xyzw ACC, %1, %2x" : "=r"(d) : "j"(x), "j"(v));
        __asm__("vmadday.xyzw ACC, %2, %3y" : "=r"(d) : "0"(d), "j"(y), "j"(v));
        __asm__("vmaddaz.xyzw ACC, %2, %3z" : "=r"(d) : "0"(d), "j"(m[2]), "j"(v));
        __asm__("vmaddw.xyzw %0, $vf0, %1w" : "+j"(y) : "j"(v), "r"(d));
        target = y;
        target = vu0_add_xyz(target, p);
    }
    func_L00_005C2100(vars->cam, player->pad, &target, &D_00222950, &target, camOption, 0, 1.0f);
    if (player->isLocal) {
        s32 index = vars->seat->player->ops->f4C(vars->seat->player);
        func_L01_00563CF0(vars->cam, index);
        func_0043A118(index, 0, 0, D_002222E8[vars->zoomed] * 0.017453292f, 0.005f, 0.2f, 0.0f);
    }
}
