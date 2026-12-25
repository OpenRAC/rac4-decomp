/* cflags: -O2 -G8 -Wa,-G0 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u16 D_00110920[];
extern u8 D_00110930[];
extern u8 D_00100080[];
extern u8 D_00221270[2];
extern u8 D_00265D60[];
extern s32 loaded_vu1_program;
extern s32 display_list_cursor;
extern s32 D_00221404[2];
extern s32 D_00221E18[];
extern s32 D_00221E2C;
extern s32 D_00221E3C;
extern s32 D_00221318;
extern s32 vram_alloc_base;
extern s32 D_00221310;
extern s32 vram_alloc_ptr;
extern u8 *D_0022144C;
extern s32 D_00221E24;
extern s32 D_00221408;
extern s32 D_00221448;
extern s32 D_00221E34;

extern void func_004E7878(u8 *, s32);
extern void func_004E7450(u8 *);
extern void gs_set_register_cached(void *, s32, u64, s32);

/* Sets up moby drawing: loads the VU1 program and GS TEST register and resets the frame's drawing pointers. */
void moby_draw_begin(void) {
    s32 dma;
    s32 used;
    s32 limit;
    s32 early;
    s32 slot;

    func_004E7878(D_00110930, D_00110920[0]);
    loaded_vu1_program = 6;
    func_004E7450(D_00100080);
    gs_set_register_cached(D_00221270, 0x47, 0x5360B, 0);
    dma = display_list_cursor;
    D_00221404[0] = dma;
    dma += 0x10;
    D_00221448 = 0;
    used = dma - D_00221E18[D_00221E2C];
    D_00221E34 = used;
    early = vram_alloc_base;
    slot = D_00221310;
    limit = D_00221E3C;
    if (limit < used) {
        limit = used;
    }
    vram_alloc_ptr = early;
    D_0022144C = D_00265D60;
    D_00221E24 = D_00221318 - 0x8000;
    D_00221408 = slot;
    D_00221E3C = limit;
    display_list_cursor = dma;
}
