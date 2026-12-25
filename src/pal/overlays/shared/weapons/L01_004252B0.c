/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

extern vu0_q func_004784B8(f32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
s32 D_L01_00221234 = 8;
extern u8 D_L01_00396410[];
typedef struct {
    vu0_q zero0;
    vu0_q zero1;
    u8 pad[0x78];
    s32 release;
    u8 *owner;
    s32 age;
    s32 life;
    s32 done;
    s32 unused;
} Arc;

// Claims a free arc slot and gives it randomised positions, angles and speeds.
void func_L01_004252B0(u8 *owner, vu0_q *end, s32 life) {
    s32 i;
    u8 *arc;

    for (i = 0; i < D_L01_00221234; i++) {
        arc = D_L01_00396410 + i * 0xB0;
        if (*(u8 **)(arc + 0x9C) == 0) {
            vu0_q v;

            *(u8 **)(arc + 0x9C) = owner;
            *(vu0_q *)(arc + 0x20) = *(vu0_q *)(owner + 0x10);
            *(vu0_q *)(arc + 0x40) = *end;
            v = func_004784B8(0.1f);
            __asm__("vadd.xyz %0, %0, %1" : "+j"(*(vu0_q *)(arc + 0x20)) : "j"(v));
            *(f32 *)(arc + 0x50) = func_00472EB8(-3.14159274f, 3.14159274f);
            *(f32 *)(arc + 0x54) = func_00472EB8(-3.14159274f, 3.14159274f);
            *(f32 *)(arc + 0x58) = func_00472EB8(-3.14159274f, 3.14159274f);
            *(f32 *)(arc + 0x74) = func_00472EB8(-3.14159274f, 3.14159274f);
            *(f32 *)(arc + 0x78) = func_00472EB8(-3.14159274f, 3.14159274f);
            *(f32 *)(arc + 0x7C) = func_00472EB8(-3.14159274f, 3.14159274f);
            *(f32 *)(arc + 0x5C) = func_00472F10(0.001f, 0.005f);
            *(f32 *)(arc + 0x60) = func_00472F10(0.001f, 0.005f);
            *(f32 *)(arc + 0x64) = func_00472F10(0.001f, 0.005f);
            *(f32 *)(arc + 0x80) = func_00472F10(0.001f, 0.005f);
            *(f32 *)(arc + 0x84) = func_00472F10(0.001f, 0.005f);
            *(f32 *)(arc + 0x88) = func_00472F10(0.001f, 0.005f);
            *(f32 *)(arc + 0x68) = func_00472EB8(3.25f, 4.75f);
            *(f32 *)(arc + 0x6C) = func_00472EB8(3.25f, 4.75f);
            *(f32 *)(arc + 0x70) = func_00472EB8(3.25f, 4.75f);
            *(f32 *)(arc + 0x8C) = func_00472EB8(3.25f, 4.75f);
            *(f32 *)(arc + 0x90) = func_00472EB8(3.25f, 4.75f);
            *(f32 *)(arc + 0x94) = func_00472EB8(3.25f, 4.75f);
            {
                Arc *e = (Arc *)arc;

                e->life = life;
                e->done = 0;
                e->release = 17;
                qzero_f4(arc);
                qzero_f4(arc + 0x10);
                e->age = life;
            }
            break;
        }
    }
}
