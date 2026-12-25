#include "common.h"
#include "names/level_00.h"

/* Set the three float fields of each entry in `tie_classes` (up to D_00222DD4) from its state flags. */
extern s32 D_00222DD4;
extern void *tie_classes[];

/* For each tie class, overwrites the three floats at +0x10 when its byte at +0xE or +0xD is set,
   with values that are probably draw distances. */
void func_L00_00670668(void) {
    s32 i;
    void **q;
    u8 *t;

    i = 0;
    if (D_00222DD4 > 0) {
        q = tie_classes;
        do {
            t = (u8 *)*q;
            if (t[0xE] != 0) {
                *(f32 *)(t + 0x10) = -1000.0f;
                *(f32 *)((u8 *)*q + 0x14) = -1000.0f;
                *(f32 *)((u8 *)*q + 0x18) = -1000.0f;
            } else if (t[0xD] != 0) {
                *(f32 *)(t + 0x10) = -1000.0f;
                *(f32 *)((u8 *)*q + 0x14) = -1000.0f;
                *(f32 *)((u8 *)*q + 0x18) = 1000000.0f;
            }
            i++;
            q++;
        } while (i < D_00222DD4);
    }
}
