#include "common.h"

#include "vu0.h"
#include "names/levels.h"

extern s32 func_L00_005E60D0(s32, s32);
extern f32 func_L00_005E6118(f32, f32);
extern f32 func_L00_005E6170(f32, f32);
extern f32 func_L00_005E61D0(void);
extern vu0_q vector_random_components_in_range(f32, f32);
extern u8 D_22D510[];

/* Takes the first free record of a 128-entry table at D_22D510 and fills it with a kind, a
   position, a random velocity, random sizes, a lifetime, an angle and a spin; does nothing when
   the table is full. */
void moby_rising_mark_spawn(s32 kind, vu0_q *position, s32 owner) {
    u8 *record = D_22D510;
    u8 *end = record + 0x2800;
    vu0_q v;
    s32 lifetime;

    for (;;) {
        if (*(s32 *)(record + 0x44) == 0) {
            *(s32 *)(record + 0x30) = owner;
            *(s32 *)(record + 0x44) = kind;
            v = *position;
            qzero(record + 0x10);
            *(vu0_q *)record = v;
            *(vu0_q *)(record + 0x10) = vector_random_components_in_range(0.0833333358f, 0.166666672f);
            *(s32 *)(record + 0x38) = 0x800000;
            *(f32 *)(record + 0x20) = func_L00_005E6118(0.100000001f, 0.300000012f);
            *(f32 *)(record + 0x24) = func_L00_005E6118(0.400000006f, 0.5f);
            lifetime = func_L00_005E60D0(0x19, 0x28);
            *(s32 *)(record + 0x3C) = lifetime;
            *(s32 *)(record + 0x40) = lifetime;
            *(f32 *)(record + 0x2C) = func_L00_005E61D0();
            *(f32 *)(record + 0x28) = func_L00_005E6170(180.0f, 360.0f) * 0.0174532924f * 0.0166666675f;
            return;
        }
        record += 0x50;
        if ((s32)record >= (s32)end) {
            return;
        }
    }
}
