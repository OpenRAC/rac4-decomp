/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q start;
    vu0_q end;
} Shape;

typedef struct {
    u8 pad0[0x5E];
    u16 f5E;
} Reaction;

typedef struct {
    vu0_q pos;
    u8 pad10[0x460];
} View;

typedef u8 *TextureTable[0x80];

extern View cameras[];
extern s32 current_view;
extern s32 D_L00_00222390[2];
extern TextureTable D_00270A18;
f32 D_0021E8B8 = 2.0f;
s32 D_0021E8C0 = 0x204080;
s32 D_0021E8C4 = 0x62;

extern s32 func_0046CE70(void *, s32);
extern void func_00473078(vu0_q *, f32, f32);
extern f32 func_00472F10(f32, f32);
extern f32 func_00472EB8(f32, f32);
extern s32 func_00472E70(s32, s32);
extern u8 *func_00495140(vu0_q *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern vu0_q func_004784B8(f32);
extern Reaction *func_00476F40(void *);
extern s32 func_004757A0__pal(void *, s32, void *, s32, f32);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);

static __inline__ vu0_q with_w_one(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Moves a point. */
static __inline__ void move(vu0_q *point, vu0_q offset) {
    *point = vu0_add_xyz(*point, offset);
}

static __inline__ void copy(vu0_q *out, vu0_q v) {
    *out = v;
}

/* Throws sparks over an object that has a reaction set: two-layer ones on its collision spheres and
 * smoke on its capsules when it has any, else sparks on up to 16 points of its surface. */
void moby_spawn_death_flames(u8 *obj) {
    vu0_q points[16];
    f32 pair[2];
    Reaction *reaction = func_00476F40(obj);

    if (reaction != 0) {
        s32 shapeCount = func_0046CE70(obj, 0);

        if (shapeCount != 0) {
            Shape *shape = (Shape *)0x70000000;
            s32 k;
            s32 n;

            for (k = 0; k < shapeCount; k++, shape++) {
                vu0_q start = shape->start;
                f32 radius = vec_w(start);

                if (radius == 0.0f) {
                    vu0_q pos;
                    vu0_q offset;
                    f32 size;
                    u8 *spark;

                    copy(&pos, start);
                    pos = with_w_one(pos);
                    func_00473078(&offset, 0.0f, radius);
                    pos = vu0_add_xyz(pos, offset);
                    n = func_00472F10(2.0f, 5.0f);
                    size = func_00472EB8(0.7f, 1.0f) * radius;
                    func_00495140(&pos, D_L00_00222390, (func_00472E70(10, 15) * 5 + 2) / 6, 0x407FFF, n, 0x7F, 0x7F,
                                  size * 210000.0f, 0.01f * 210000.0f, -0.0012f, 1);
                    n *= -2;
                    spark = func_00495140(&pos, D_L00_00222390, (func_00472E70(10, 15) * 5 + 2) / 6, 0x20FF, n, 0x30, 0x30,
                                             (size *= 6.0f) * 210000.0f, 0.02f * 210000.0f, -0.0012f, 0);
                    if (spark != 0) {
                        spark[2] = *D_00270A18[0x198 / 4];
                    }
                } else {
                    vu0_q pos;
                    vu0_q jitter;
                    f32 size;
                    u8 *puff;
                    vu0_q from = with_w_one(start);
                    vu0_q to = with_w_one(shape->end);
                    f32 t = func_00472EB8(0.0f, 1.0f);

                    pos = vu0_lerp_xyz(from, to, vu0_float_x(t));
                    jitter = func_004784B8(radius * 0.4f);
                    move(&pos, jitter);
                    n = func_00472F10(2.0f, 5.0f);
                    size = func_00472EB8(0.7f, 1.0f) * radius;
                    puff = func_00495140(&pos, D_L00_00222390, (func_00472E70(10, 15) * 5 + 2) / 6, 0, n, 0x4F, 0x4F,
                                             size * 210000.0f, 0.01f * 210000.0f, -0.0012f, 1);
                    n *= -2;
                    if (puff != 0) {
                        puff[2] = *D_00270A18[D_0021E8C4];
                        puff[3] = 0x44;
                    }
                    puff = func_00495140(&pos, D_L00_00222390, (func_00472E70(10, 15) * 5 + 2) / 6, D_0021E8C0, n, 0x20, 0x10,
                                             size * 4.0f * 210000.0f, 0.02f * 210000.0f, -0.0012f, 0);
                    if (puff != 0) {
                        puff[2] = *D_00270A18[0xD4 / 4];
                    }
                }
            }
        } else {
            s32 vf15;
            s32 pointCount;
            f32 angle;
            f32 speed;
            vu0_q view;
            vu0_q here;
            s32 joints;
            s32 i;
            s32 n;
            s32 j;
            f32 size;
            u8 *spark;

            for (i = 15; i != -1; i--) {
            }
            joints = reaction->f5E;
            pointCount = func_004757A0__pal(obj, 0x10, points, joints, D_0021E8B8);
            here = *(vu0_q *)(obj + 0x10);
            view = cameras[current_view].pos;
            angle = func_00454208(vec_x(view) - vec_x(here), vec_y(view) - vec_y(here));
            for (j = 0; j < pointCount; j++) {
                n = func_00472F10(2.0f, 5.0f);
                size = func_00472EB8(0.6f, 1.0f) * 0.1f;
                speed = func_00472EB8(9.0f, 12.0f);
                vu0_sin_cos(func_00454328(angle, func_00472F10(0.0f, 1.3962634f)), pair, vf15);
                speed = func_00472EB8(0.0f, 12.0f);
                func_00495140(&points[j], D_L00_00222390, (func_00472E70(30, 50) * 5 + 2) / 6, 0x407FFF, n, 0x7F, 0x7F,
                              size * 210000.0f, 0.01f * 210000.0f, 0.0012f, 1);
                n *= -2;
                spark = func_00495140(&points[j], D_L00_00222390, (func_00472E70(30, 50) * 5 + 2) / 6, 0x20FF, n, 0x30, 0x30,
                                         (size *= 6.0f) * 210000.0f, 0.02f * 210000.0f, 0.0012f, 0);
                if (spark != 0) {
                    spark[2] = *D_00270A18[0xD4 / 4];
                }
            }
        }
    }
}
