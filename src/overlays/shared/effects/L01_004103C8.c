/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    u8 p0[0x20];
    vu0_q f20;
    u8 p30[0x38 - 0x30];
    s32 f38;
    u8 p3C[0x50 - 0x3C];
    vu0_q f50;
} Vars;

typedef struct {
    u8 p0[0x10];
    vu0_q pos;
    u8 f20;
    u8 p21[0xAC - 0x21];
    Vars *vars;
} Obj;

extern vu0_q func_0047ACC0(vu0_q, s32);
extern s32 timer_tick(s32 *);
extern void moby_delete(void *);
extern int func_0047BDC0(vu0_q, f32, f32 *);
extern s32 rand_below(s32);
extern u8 *func_00493888(vu0_q *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void callback_list_append(void *, void (*)(void *), void *);
extern void func_L01_004106A0(void *);
f32 D_00220FB0 = 40.0f;
f32 D_00220FB4 = 80.0f;
f32 D_00220FB8 = 120.0f;
extern s32 D_00222B50;
extern s32 draw_callbacks;
typedef struct { u8 p0[0xD4]; u8 *xD4; } Tbl;
extern Tbl D_00298958;

static inline s32 outsideBounds(vu0_q v)
{
    return vec_x(v) < 2.0f || vec_x(v) > 1021.0f ||
        vec_y(v) < 2.0f || vec_y(v) > 1021.0f ||
        vec_z(v) < 2.0f || vec_z(v) > 1021.0f;
}

/* Updates a shot tracer: moves it, removes it when its timer ends, spawns flashes near the camera and queues its draw. */
void func_L01_004103C8(Obj *tracer)
{
    Vars *vars = tracer->vars;
    vu0_q *pos = &tracer->pos;
    f32 dist[4];
    u8 *flash;
    s32 spin;
    u8 outside;

    func_0047ACC0(tracer->pos, 1);
    if (tracer->f20 == 0) {
        vars->f50 = vu0_add_xyz(vars->f50, vars->f20);
        if (timer_tick(&vars->f38)) {
            moby_delete(tracer);
            return;
        }
        if (func_0047BDC0(vu0_set_w(*pos, vu0_w_const(0x3F00)), D_00220FB8, dist) > 0) {
            if (dist[0] < D_00220FB0 * D_00220FB0) {
                spin = rand_below(0xFF);
                flash = func_00493888(&tracer->pos, &D_00222B50, 2, 0x202080, spin, 0x40, 0x10, 420000.0f, 420000.0f, 0.0f, 0);
                if (flash != NULL) {
                    flash[2] = *D_00298958.xD4;
                }
                spin = (spin + 0x80) % 0xFF;
                flash = func_00493888(&tracer->pos, &D_00222B50, 2, 0x202080, spin, 0x40, 0x10, 420000.0f, 420000.0f, 0.0f, 0);
                if (flash != NULL) {
                    flash[2] = *D_00298958.xD4;
                }
            } else if (dist[0] < D_00220FB4 * D_00220FB4) {
                spin = rand_below(0xFF);
                flash = func_00493888(&tracer->pos, &D_00222B50, 2, 0x202080, spin, 0x40, 0x10, 420000.0f, 420000.0f, 0.0f, 0);
                if (flash != NULL) {
                    flash[2] = *D_00298958.xD4;
                }
            }
            callback_list_append(&draw_callbacks, func_L01_004106A0, tracer);
        }
    }
    outside = outsideBounds(tracer->pos);
    if (outside) {
        moby_delete(tracer);
    }
}
