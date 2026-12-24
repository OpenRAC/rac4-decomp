/* cflags: -fno-sched-interblock @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x60 - 0x20];
    s32 color;
} Object;

extern u8 D_00171D38[];
f32 D_00220CE4 = 1.4f;
extern s32 D_0022218C[1];
extern s32 D_00223240[2];
extern s32 D_00223250[2];
extern vu0_q D_003B1820[];
extern s32 D_004CF008[];
extern Object *func_0046D820(s32);
extern f32 func_00453940(f32);
extern s32 func_00453C68(s32, s32, f32);
extern void func_0046E728(Object *);
extern void func_0046EDD8(Object *);
extern void func_004706F0(Object *);

/* A place with its x and y times a scale. */
static __inline__ vu0_q scaled(vu0_q v, const f32 *scale) {
    __asm__("vmulx.x %0, %0, %1x" : "+j"(v) : "j"(vu0_float_here(*scale)));
    __asm__("vmulx.y %0, %0, %1x" : "+j"(v) : "j"(vu0_float_here(*scale)));
    return v;
}

/* Where a wave with a period in frames stands now, as an angle from -pi to pi. */
static __inline__ f32 phase(s32 period) {
    return (D_0022218C[0] % period) / (f32)period * 2.0f * 3.1415927f - 3.1415927f;
}

/* Places the models of the player slots that are in use on the menu and lets each one's color pulse once in 120 frames
 * between all of it and a third of it. */
void func_L00_007180F8(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_00223240[i] != -1) {
            Object *object = func_0046D820(i);

            if (object != 0) {
                s32 *color;
                s32 dark;
                f32 angle;

                if (D_00171D38[0xB3] != 0) {
                    object->position = scaled(D_003B1820[i], &D_00220CE4);
                } else {
                    object->position = D_003B1820[i];
                }
                angle = phase(120);
                color = &D_004CF008[D_00223250[i]];
                dark = *color / 3;
                object->color = func_00453C68(*color, dark, (func_00453940(angle) + 1.0f) * 0.5f);
                func_0046E728(object);
                func_0046EDD8(object);
                func_004706F0(object);
            }
        }
    }
}
