#include "common.h"
#include "names/game_data.h"

extern void func_004E7878(s32 word_a, s32 tag);

extern u16 D_00118150[];
extern s32 D_00118160[];
extern s32 *display_list_cursor;
extern s32 D_00221F70;
extern s32 D_00003E80;

s32 D_002209F4 = 0;

/* Appends a VIF packet to the display list that sets the mask and write cycle, starts the VU1
   program at 0x3E80 and clears base and offset. The first call also queues the program upload. */
void func_004FB860(void)
{
    if (D_002209F4 == 0) {
        func_004E7878((s32)D_00118160, D_00118150[0]);
        D_002209F4 = 1;
    }
    D_00221F70 = 0;
    display_list_cursor[0] = 0x10000001;
    display_list_cursor[2] = 0x20000000;
    display_list_cursor[3] = 0xCFCFCFCF;
    display_list_cursor[4] = 0x01000404;
    display_list_cursor[5] = ((s32)&D_00003E80 >> 3) | 0x14000000;
    display_list_cursor[6] = 0x03000000;
    display_list_cursor[7] = 0x02000000;
    display_list_cursor += 8;
}
