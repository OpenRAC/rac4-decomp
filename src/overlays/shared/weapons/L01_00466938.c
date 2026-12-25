/* cflags: -fno-schedule-insns */
#include "common.h"
#include "names/level_01.h"

/* Initializes two render records with their per-record starting values. */
typedef struct {
    u32 f00;
    u32 f04;
    u8 f08;
    u8 pad09[3];
    u32 f0C;
    u8 pad10[0x30];
} DrawRecord;

typedef struct DrawParameters DrawParameters;
typedef struct DrawContext DrawContext;

extern DrawContext draw_camera;
extern DrawParameters D_L01_003A96F0;
extern void func_004512D0(DrawContext *, DrawRecord *, s32, const DrawParameters *, s32);

/* Sets up the two ribbon records of a beam, taking the first two words of each from the two
   arrays and clearing the flag byte and the word at +0xC. */
void func_L01_00466938(DrawRecord *records, const u32 *start_values_a, const u32 *start_values_b)
{
    s32 i;

    func_004512D0(&draw_camera, records, 2, &D_L01_003A96F0, 1);
    for (i = 0; i < 2; i++) {
        records[i].f08 = 0;
        records[i].f0C = 0;
        records[i].f00 = start_values_a[i];
        records[i].f04 = start_values_b[i];
    }
}

