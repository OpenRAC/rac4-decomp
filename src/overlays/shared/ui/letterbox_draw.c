#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef int u128 __attribute__((mode(TI)));

extern s32 letterbox_active;
extern s32 letterbox_step;
extern u8 widescreen_enabled[];
extern u8 *dma_packet_ptr;
extern u128 letterbox_setup_giftag;
extern u128 letterbox_quad_giftag;
extern s32 screen_info[];

/* Slides two black bars in from the top and bottom while `letterbox_active` is set and back out when it
   clears, moving one step per call up to 52. */
void letterbox_draw(void) {
    s32 *screen;
    u8 *packet;
    s32 step;
    s64 depth;

    if (letterbox_active != 0) {
        if (letterbox_step < 0x34) {
            letterbox_step++;
        }
    } else {
        if (letterbox_step == 0) {
            return;
        }
        letterbox_step--;
    }
    step = letterbox_step;
    if (step == 0) {
        return;
    }
    if (widescreen_enabled[0] != 0) {
        return;
    }
    *(u32 *)(dma_packet_ptr + 0) = 0x10000007;
    *(u32 *)(dma_packet_ptr + 4) = 0;
    *(u32 *)(dma_packet_ptr + 8) = 0;
    *(u32 *)(dma_packet_ptr + 12) = 0x50000007;
    *(u128 *)(dma_packet_ptr = dma_packet_ptr + 16) = letterbox_setup_giftag;
    *(s16 *)dma_packet_ptr = -0x7FFF;
    {
        u8 *t = dma_packet_ptr + 16;
        dma_packet_ptr = t;
        *(u64 *)(t + 0) = 0x104;
        *(u64 *)(t + 8) = 0x80000000;
    }
    *(u128 *)(dma_packet_ptr = dma_packet_ptr + 16) = letterbox_quad_giftag;
    *(s16 *)dma_packet_ptr = -0x7FF8;
    screen = screen_info;
    depth = 0x00FFFFF300000000LL;
    packet = dma_packet_ptr + 16;
    dma_packet_ptr = packet;
    *(u64 *)(packet + 0x00) = screen[4] | ((s64)screen[5] << 16) | depth;
    *(u64 *)(packet + 0x08) = screen[4] | ((s64)(screen[5] + step * 16) << 16) | depth;
    *(u64 *)(packet + 0x10) = screen[6] | ((s64)screen[5] << 16) | depth;
    *(u64 *)(packet + 0x18) = screen[6] | ((s64)(screen[5] + step * 16) << 16) | depth;
    *(u64 *)(packet + 0x20) = screen[6] | ((s64)screen[7] << 16) | depth;
    *(u64 *)(packet + 0x28) = screen[6] | ((s64)(screen[7] - step * 16) << 16) | depth;
    *(u64 *)(packet + 0x30) = screen[4] | ((s64)screen[7] << 16) | depth;
    *(u64 *)(packet + 0x38) = screen[4] | ((s64)(screen[7] - step * 16) << 16) | depth;
    dma_packet_ptr += 0x40;
}
