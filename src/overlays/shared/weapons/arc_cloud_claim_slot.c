/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern vu0_q vector_random_in_box(f32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
s32 arc_cloud_slot_count = 8;
extern u8 arc_cloud_slots[];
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
void arc_cloud_claim_slot(u8 *owner, vu0_q *end, s32 life) {
    s32 i;
    u8 *arc;

    for (i = 0; i < arc_cloud_slot_count; i++) {
        arc = arc_cloud_slots + i * 0xB0;
        if (*(u8 **)(arc + 0x9C) == 0) {
            vu0_q v;

            *(u8 **)(arc + 0x9C) = owner;
            *(vu0_q *)(arc + 0x20) = *(vu0_q *)(owner + 0x10);
            *(vu0_q *)(arc + 0x40) = *end;
            v = vector_random_in_box(0.1f);
            __asm__("vadd.xyz %0, %0, %1" : "+j"(*(vu0_q *)(arc + 0x20)) : "j"(v));
            *(f32 *)(arc + 0x50) = rand_range(-3.14159274f, 3.14159274f);
            *(f32 *)(arc + 0x54) = rand_range(-3.14159274f, 3.14159274f);
            *(f32 *)(arc + 0x58) = rand_range(-3.14159274f, 3.14159274f);
            *(f32 *)(arc + 0x74) = rand_range(-3.14159274f, 3.14159274f);
            *(f32 *)(arc + 0x78) = rand_range(-3.14159274f, 3.14159274f);
            *(f32 *)(arc + 0x7C) = rand_range(-3.14159274f, 3.14159274f);
            *(f32 *)(arc + 0x5C) = rand_range_signed(0.001f, 0.005f);
            *(f32 *)(arc + 0x60) = rand_range_signed(0.001f, 0.005f);
            *(f32 *)(arc + 0x64) = rand_range_signed(0.001f, 0.005f);
            *(f32 *)(arc + 0x80) = rand_range_signed(0.001f, 0.005f);
            *(f32 *)(arc + 0x84) = rand_range_signed(0.001f, 0.005f);
            *(f32 *)(arc + 0x88) = rand_range_signed(0.001f, 0.005f);
            *(f32 *)(arc + 0x68) = rand_range(3.25f, 4.75f);
            *(f32 *)(arc + 0x6C) = rand_range(3.25f, 4.75f);
            *(f32 *)(arc + 0x70) = rand_range(3.25f, 4.75f);
            *(f32 *)(arc + 0x8C) = rand_range(3.25f, 4.75f);
            *(f32 *)(arc + 0x90) = rand_range(3.25f, 4.75f);
            *(f32 *)(arc + 0x94) = rand_range(3.25f, 4.75f);
            {
                Arc *e = (Arc *)arc;

                e->life = life;
                e->done = 0;
                e->release = 20;
                qzero_f4(arc);
                qzero_f4(arc + 0x10);
                e->age = life;
            }
            break;
        }
    }
}
