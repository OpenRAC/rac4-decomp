#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x64];
    s32 f64;
    u8 pad68[0x9C];
    s32 f104;
    u8 f108;
    u8 f109;
    u8 f10A;
    u8 f10B;
    u8 pad10C[8];
    s16 f114;
    s16 f116;
    f32 f118;
    s32 f11C;
    f32 f120;
} Vars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x8B];
    Vars *pvars;
    u8 padB0[0x48];
    f32 yaw;
} Moby;

extern void moby_set_interact_record(void *, s32, s32, s32, void *);
extern s32 func_L01_0058A760(void *);
extern void func_00474368(void *, s32, s32);

s32 timed_turner_init(Moby *m) {
    Vars *v;

    if (m->state != 0) {
        return 0;
    }
    v = m->pvars;
    moby_set_interact_record(m, 5, 1, 1, NULL);
    v->f114 = 0;
    v->f116 = 0;
    v->f118 = m->yaw;
    v->f11C = 0;
    v->f64 = 0;
    v->f120 = 1.0f;
    if (func_L01_0058A760(m) != 0) {
        v->f109 = 1;
    }
    if (v->f10B != 0) {
        if (v->f109 != 0) {
            v->f116 = v->f104 * 50.0f;
            func_00474368(m, 2, -1);
            return 1;
        }
    } else if (v->f109 != 0) {
        func_00474368(m, 4, -1);
        return 1;
    }
    if (v->f10A != 0) {
        func_00474368(m, 6, -1);
    } else {
        func_00474368(m, 5, -1);
    }
    return 1;
}
