#include "common.h"
#include "names/level_00.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u8 f10;
    u8 pad11[0x20 - 0x11];
    u128 f20;
    u8 pad30[0x40 - 0x30];
    void *f40;
} Type2;

typedef struct {
    s32 f0;
    s32 f4;
} Type1;

typedef struct {
    u8 pad0[8];
    Type1 *f8;
} Type0;

extern Type2 *func_L00_005BD3C0(s16);
extern void func_L00_0066CD78(s32);
extern s32 func_L00_0066D510(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern u128 camera_position[];
extern s32 D_0022CEE0[];

/* Keeps a moby's looping sound placed at the camera: starts it while a global sound switch is on
   and stops it when the switch is off. */
void func_L00_00592378(Type0 *self) {
    Type1 *pvars = self->f8;
    Type2 *sound;
    s32 playing;

    if (func_L00_005BD3C0(pvars->f4) != NULL) {
        u128 *camera_position_ptr = camera_position;
        sound = func_L00_005BD3C0(pvars->f4);
        if (sound != NULL) {
            sound->f20 = *camera_position_ptr;
        }
    }
    playing = 0;
    sound = func_L00_005BD3C0(pvars->f4);
    if (sound != NULL && self == sound->f40) {
        playing = sound->f10 != 0;
    }
    if (D_0022CEE0[0] != 0) {
        if (!playing) {
            pvars->f4 = func_L00_0066D510(pvars->f0, 0x15, (s32)self, 0x400);
        }
    } else if (playing) {
        func_L00_0066CD78(pvars->f4);
        pvars->f4 = -1;
    }
}
