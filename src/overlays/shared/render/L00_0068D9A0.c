/* cflags: -mno-split-addresses */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x62];
    s8 f62;
    u8 pad63[4];
    u8 f67;
    u16 f68;
    u8 pad6A[0x22];
    u8 f8C;
} Type1;

Type1 *D_002202F8 = 0;
u8 D_00223102 = 0;
extern u8 D_00223101[], D_00223100[], D_00223103[], D_00223110[];
extern vu0_q camera_position[];
extern void *D_00223084;
extern u32 *dma_packet_ptr;

extern s32 class_vtable_get_kind0(s32, s32);
extern void screen_layers_drift_update(vu0_q, vu0_q *);
extern void screen_layers_wander_update(void);
extern void func_L00_0068D478(void);
extern void screen_layer_draw(s64 **, s32);
extern void func_004F8778(void *, s32, s32, s32, s32, s32, u32, s32);

/* Update the display effect and emit its optional overlay packet. */
void func_L00_0068D9A0(void) {
    Type1 *state;
    if (!class_vtable_get_kind0(0x2022, 0x50)) {
        screen_layers_drift_update(camera_position[0], camera_position + 2);
        screen_layers_wander_update();
        func_L00_0068D478();
    }
    state = D_002202F8;
    if (state->f62 >= 0) {
        u32 color = (D_00223102 << 16) | (D_00223101[0] << 8) | D_00223100[0];
        func_004F8778(D_00223084, 0x100, 0x100, state->f67 != 0,
                     0, D_00223103[0], color, -1);
    }
    if (D_00223110[0] && D_002202F8->f68) {
        s64 *start = (s64 *)(dma_packet_ptr + 4);
        s64 *write = start;
        s32 i;
        u32 count;
        *write++ = 0x1000000000000008UL;
        *write++ = 0xE;
        for (i = 0; i < 2; ++i) {
            screen_layer_draw(&write, i);
        }
        count = (u32)((u8 *)write - (u8 *)start) >> 4;
        dma_packet_ptr[0] = 0x10000000 | count;
        dma_packet_ptr[1] = 0;
        dma_packet_ptr[2] = 0;
        dma_packet_ptr[3] = 0x50000000 | count;
        dma_packet_ptr += count * 4 + 4;
        func_004F8778(D_00223084, 0x100, 0xD0, D_002202F8->f8C != 0,
                     1, 0x80, 0x808080, 0xFFFF);
    }
}
