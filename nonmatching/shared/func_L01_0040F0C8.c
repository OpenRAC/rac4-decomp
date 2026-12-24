/* Not matching yet: BYTES 58/492 (tools/try_func.py func_L01_0040F0C8 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern u8 *func_0046B930(s32 classId, s32 privateSize);
extern f32 func_004725D8(f32, f32);
extern s32 func_004EA7C0(u8 *, s32, s32, f32, f32, f32);
extern void func_00421AD8(u8 *);
extern void func_004706F0(u8 *);
extern s32 func_00547D58(void *, s32);

u8 *func_L01_0040F0C8(s32 launcher, vu0_q *position, vu0_q *velocity, s32 shot, s32 thrower, s32 ratchet, s32 extra, s32 kind) {
    u8 *bomb = func_0046B930(0x108E, 0xC0);
    u8 *vars;
    f32 *spin;
    s32 stamp;
    s32 fuse;
    vu0_q axis;
    vu0_q saved[1];

    if (bomb == 0)
        return 0;
    {
        stamp = 0xFF;
        bomb[0x30] = stamp;
        *(u16 *)(bomb + 0x32) = stamp;
        bomb[0x31] = 1;
        bomb[0x20] = 0;
        vars = *(u8 **)(bomb + 0xAC);
        *(vu0_q *)(bomb + 0x10) = *position;
        *(vu0_q *)(vars + 0x40) = *velocity;
        *(s32 *)(bomb + 0xB8) = launcher;
        *(f32 *)(bomb + 0x70) = 0.01f;
        *(s32 *)(vars + 0x9C) = 0xB4;
        {
            f32 r1 = func_004725D8(0.05235988274216652f, 0.10471976548433304f);
            f32 r2 = func_004725D8(0.05235988274216652f, 0.10471976548433304f);
            *(f32 *)(vars + 0x50) = r1;
            spin = (f32 *)(vars + 0x50);
            spin[1] = r2;
            spin[3] = 0.0f;
            spin[2] = 0.0f;
        }
        *(s32 *)(vars + 0x90) = ratchet;
        *(s32 *)(vars + 0x94) = thrower;
        *(s32 *)(vars + 0xA8) = extra;
        *(s32 *)(vars + 0xA4) = shot;
        *(u8 *)(vars + 0x98) = kind;
        *(s16 *)(vars + 0x9A) = 0;
        if ((u8)kind == 1)
            *(s16 *)(vars + 0x9A) = 0xD2;
        *(s32 *)(vars + 0xA0) = func_004EA7C0(bomb, 0, 0, 1.0f, 1.0f, 1.0f);
        axis = vu0_rotated_axis();
        saved[0] = axis;
        *(vu0_q *)(vars + 0x70) = axis;
        func_00421AD8(vars);
        func_004706F0(bomb);
        stamp = func_00547D58(*(void **)(*(u8 **)(vars + 0x90) + 0x26E4), 7);
        if (stamp >= 0x62)
            *(s32 *)(vars + 0xB0) = 2;
        else if (stamp >= 9)
            *(s32 *)(vars + 0xB0) = 1;
        return bomb;
    }
}
