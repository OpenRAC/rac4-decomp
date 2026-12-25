/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

void func_004E3C40(void);
s32 func_004E3DA8(s32);
void func_004E7B88(void);
extern s32 vram_alloc_ptr;
extern s32 D_00221D34;
extern s32 *D_00221D2C;
extern s32 *display_list_cursor;

/* Uploads the terrain textures: links a side chain into the DMA list, fills it, and keeps the
   largest amount of texture memory used. */
void tfrag_upload_textures(void)
{
    s32 *link_tag;
    s32 used;

    link_tag = display_list_cursor;
    display_list_cursor = link_tag + 4;
    D_00221D2C[0] = 0x20000000;
    D_00221D2C[1] = (s32)display_list_cursor;
    D_00221D2C[2] = 0;
    D_00221D2C[3] = 0;
    func_004E3C40();
    used = func_004E3DA8(vram_alloc_ptr);
    func_004E7B88();
    if (D_00221D34 < used) {
        D_00221D34 = used;
    }
    display_list_cursor[0] = 0x20000000;
    display_list_cursor[1] = (s32)(D_00221D2C + 4);
    display_list_cursor[2] = 0;
    display_list_cursor[3] = 0;
    display_list_cursor += 4;
    link_tag[0] = 0x20000000;
    link_tag[1] = (s32)display_list_cursor;
    link_tag[2] = 0;
    link_tag[3] = 0;
}
