#include "common.h"
#include "names/game_data.h"

extern void func_004F8DF8(s32 arg0, const void *arg1);
extern void func_004FA100(s32 **pp, s32 *size);

extern s32 D_0021DF20;
extern s32 D_0021DF24;
extern s32 D_0021DF2C;
extern s32 D_0020E300[];
extern s32 D_0020E400[];
extern s32 *display_list_cursor;
extern s32 D_00221F70;
extern s32 D_00221F78;
extern s32 D_00221F7C;
extern s32 D_00328F00[];

s32 D_002209BC = 0;

/* Appends the display list of a screen effect: a fixed packet, generated vertex data, a palette
   upload and a second fixed packet, advancing the vector unit data offset. */
void func_004FA8D0(void) {
    s32 *data_start;
    s32 data_size;
    s32 end;

    D_002209BC = 0x6000;
    display_list_cursor[0] = (D_0021DF20 >> 4) | 0x30000000;
    display_list_cursor[1] = (s32)D_0020E300;
    display_list_cursor[2] = D_00221F70 | 0x03000000;
    display_list_cursor[3] = 0x02000000;
    data_size = 0;
    display_list_cursor += 4;
    data_start = display_list_cursor + 4;
    D_00221F70 += D_00221F78;
    func_004FA100(&data_start, &data_size);
    end = (s32)data_start - 0x10;
    display_list_cursor[0] = ((end - (s32)display_list_cursor) >> 4) | 0x10000000;
    display_list_cursor[2] = D_00221F70 | 0x03000000;
    display_list_cursor[3] = 0x02000000;
    D_00221F70 += data_size;
    display_list_cursor = data_start;
    func_004F8DF8(D_0021DF2C, D_00328F00);
    display_list_cursor[0] = (D_0021DF24 >> 4) | 0x30000000;
    display_list_cursor[1] = (s32)D_0020E400;
    display_list_cursor[2] = D_00221F70 | 0x03000000;
    display_list_cursor[3] = 0x02000000;
    D_00221F70 += D_00221F7C;
    display_list_cursor += 4;
}
