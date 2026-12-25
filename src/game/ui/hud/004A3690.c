#include "ui_object.h"
#include "names/game.h"

typedef struct {
    s32 unk0;
    f32 timer;
} Type1;

extern s32 gui_element_set_image_index(s32 handle, u32 value);
extern Type1 D_00307A68[];
extern Type1 D_00307A90[][5];
extern s32 D_307B30[];
/* Keep the retail gp-relative load. The strong definition is in game/004A3848.c. */
s32 D_0021F678 __attribute__((weak)) = 0;

// Push arg1 into the message history (row arg0 in multiplayer), resend each slot with `gui_element_set_image_index` and set a 6.0 timer.
void func_004A3690(s32 arg0, s32 arg1)
{
    s32 j;

    D_307B30[9] |= 4;
    if (D_0021F678 >= 2) {
        if (D_0021F678 == 2) {
            if (arg0 == 1) {
                arg0 = 2;
            }
        }
        if (D_0021F678 == 3) {
            if (arg0 == 1) {
                arg0 = 2;
            } else if (arg0 == 2) {
                arg0 = 3;
            }
        }
        for (j = 2; j > 0; j--) {
            D_00307A90[arg0][j].unk0 = D_00307A90[arg0][j - 1].unk0;
            D_00307A90[arg0][j].timer = D_00307A90[arg0][j - 1].timer;
            gui_element_set_image_index(arg0 * 3 + 0xE0003 + j, D_00307A90[arg0][j].unk0);
        }
        gui_element_set_image_index(arg0 * 3 + 0xE0003, arg1);
        D_00307A90[arg0][0].unk0 = arg1;
        D_00307A90[arg0][0].timer = 6.0f;
    } else {
        for (j = 4; j > 0; j--) {
            D_00307A68[j].unk0 = D_00307A68[j - 1].unk0;
            D_00307A68[j].timer = D_00307A68[j - 1].timer;
            gui_element_set_image_index(j + 0xE0003, D_00307A68[j].unk0);
        }
        gui_element_set_image_index(0xE0003, arg1);
        D_00307A68[0].unk0 = arg1;
        D_00307A68[0].timer = 6.0f;
    }
}
