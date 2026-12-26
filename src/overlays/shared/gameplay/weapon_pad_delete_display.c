#include "common.h"
#include "names/levels.h"

extern void func_L00_005DD4A0(void *);

/* Deletes the two display mobys held in the pad's pvars and clears the pointers and the word at
   +0x84. */
void weapon_pad_delete_display(u8 *pad) {
    u8 *pvars = *(u8 **)(pad + 172);
    void *temp_a0 = *(void **)(pvars + 24);
    void *temp_a0_2;
    if (temp_a0 != 0) {
        func_L00_005DD4A0(temp_a0);
    }
    temp_a0_2 = *(void **)(pvars + 28);
    *(void **)(pvars + 24) = 0;
    if (temp_a0_2 != 0) {
        func_L00_005DD4A0(temp_a0_2);
    }
    *(void **)(pvars + 28) = 0;
    *(s32 *)(pvars + 132) = 0;
}
