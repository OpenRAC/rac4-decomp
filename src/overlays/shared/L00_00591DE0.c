/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 type;
    u8 f1;
    u8 f2;
    u8 active;
    s32 size;
} Vars;

extern s32 D_0021E6B4;
extern s32 D_0021DE10;
extern s32 D_001711A8[];
extern s32 *D_0021DDA4;
extern u8 *func_00510BE8(s32);
extern s32 func_L00_00695380(vu0_q, f32);
extern void func_L00_0066D810(u8 *, s32, s32, s32, s32);

static __inline__ vu0_q vu0_abs(vu0_q v) {
    __asm__("vabs.xyz %0, %0" : "+j"(v));
    return v;
}

static __inline__ s32 in_box(vu0_q v, vu0_q *p) { *p = v; return func_L00_00695380(vu0_abs(v), 1.00001001f); }

/* Sets the sound effect of a box zone: everywhere on some maps, else by the player's depth in the box. */
void func_L00_00591DE0(u8 *zone) {
    Vars *vars = *(Vars **)(zone + 8);
    s32 limit = D_0021E6B4 == 1 ? 60 : 20;
    s32 level = D_0021DE10;
    s32 depth;
    if (level > limit) {
        level -= 20;
    }
    if ((level == 15 && D_001711A8[0] != 4) || (level == 14 && D_001711A8[0] == 3) || (level == 5 && D_001711A8[0] == 7) || level == 41) {
        func_L00_0066D810(0, vars->type, vars->size, vars->f1, vars->f2);
        return;
    }
    if (*D_0021DDA4 < 2) {
        vu0_q local = vu0_sub_xyz(*(vu0_q *)(func_00510BE8(0) + 0xA0), *(vu0_q *)(zone + 0x40));
        local = vu0_set_w(local, vu0_w_bits(0));
        local = vu0_turn(local, (vu0_q *)(zone + 0x50));
        if (in_box(local, &local)) {
            depth = (f32)vars->size * ((vec_x(local) + 1.0f) * 0.5f);
            if (vars->size < depth) {
                depth = vars->size;
            }
            func_L00_0066D810(zone, vars->type, depth, vars->f1, vars->f2);
            vars->active = 1;
        } else if (vars->active != 0) {
            if (vec_x(local) > 0.0f) {
                func_L00_0066D810(0, vars->type, vars->size, vars->f1, vars->f2);
            } else {
                func_L00_0066D810(zone, 0, 0, 0, 0);
            }
            vars->active = 0;
        }
    }
}
