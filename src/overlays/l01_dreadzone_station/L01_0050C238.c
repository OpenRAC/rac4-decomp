/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q position;
    vu0_q f10;
    vu0_q direction;
    f32 f30;
    f32 f34;
    f32 f38;
    s16 f3C;
    s16 f3E;
    s16 f40;
    s16 f42;
    s16 f44;
    s16 f46;
    s16 f48;
    s16 f4A;
    f32 f4C;
    f32 f50;
    u8 pad54[0x1C];
    s16 f70;
    u8 pad72[2];
    f32 f74;
    u8 pad78[8];
} Effect;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0xC0 - 0x20];
    vu0_q basis[3];
} Obj;

typedef struct {
    u8 pad0[0x70];
    f32 f70;
} Spark;

extern Effect D_003A6320;
extern f32 func_004725D8(f32, f32);
extern void func_004329D8(Effect *, s32);
extern s32 func_00472590(s32, s32);
extern s32 func_00472560(s32);
extern Spark *func_00414308(vu0_q *, vu0_q *, s32, s32, s32, s32);

/* Puts a flash at the object's position and throws two to six sparks along dir. The speeds along velocity and the
 * object's axes are worked out and written over, as on the disc. */
void func_L01_0050C238(Obj *obj, vu0_q velocity, vu0_q dir) {
    Effect fx = D_003A6320;
    vu0_q speed;
    s32 count;
    s32 i;

    fx.f38 = func_004725D8(0.2f, 0.5f);
    fx.f34 = 1.0f;
    fx.f74 = 2.0f;
    fx.direction = dir;
    fx.f30 = 4.0f;
    fx.f42 = 35;
    fx.f40 = 45;
    fx.f70 = 1;
    fx.f4C = 0.45f;
    fx.f4A = 15;
    fx.f48 = 40;
    fx.f3E = 10;
    fx.f3C = 15;
    fx.f50 = 1.0f;
    fx.position = obj->pos;
    func_004329D8(&fx, 5);
    count = func_00472590(2, 6);
    for (i = 0; i < count; i++) {
        u32 axes = (u32)obj->basis;
        vu0_q *v = &speed;
        vu0_q a;
        vu0_q b;
        s32 mode;
        Spark *spark;

        speed = vu0_scale_xyz(velocity, vu0_lit_x(0.002777778f));
        a = *(vu0_q *)(axes + 0x20);
        speed = vu0_scale_xyz(a, vu0_float_x(func_004725D8(3.0f, 7.0f) * 0.016666668f));
        b = *(vu0_q *)(axes + 0x10);
        speed = vu0_scale_xyz(b, vu0_float_x(func_004725D8(5.0f, -5.0f) * 0.016666668f));
        speed = vu0_scale_xyz(dir, vu0_lit_x(0.083333336f));
        mode = func_00472560(3) ? 0 : 2;
        spark = func_00414308(&obj->pos, v, func_00472590(0x78, 0x96), mode, 0, 1);
        if (spark != NULL) {
            spark->f70 *= func_004725D8(0.375f, 0.625f);
        }
    }
}
