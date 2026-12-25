#include "common.h"
#include "names/level_00.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x160];
    s16 width, height, f164, base;
    s16 f168, f16A;
    u16 depthFormat;
    s16 depthBase;
} RenderTarget;

typedef struct {
    u64 base : 9;
    u64 pad9 : 7;
    u64 width : 6;
    u64 pad22 : 2;
    u64 format : 6;
    u64 pad30 : 2;
    u64 mask : 32;
} FrameRegister;

extern RenderTarget display_settings;
extern s32 *dma_packet_ptr;
extern s64 D_0021DA58;
extern void func_00453630(void *, s32);
extern void func_00138AA0(void *, s32, s32, s32, s32, s32);

/* Points drawing at a texture of 1 << x by 1 << y texels and emits the packets that set up the frame, the depth buffer and the clear. */
void func_L00_005C4E38(s32 x, s32 y, s32 address, s32 alternate, u32 value) {
    s32 shift;
    u64 *setup;
    u64 *packet;

    shift = x - 6;
    if (shift <= 0) {
        shift = 1;
    }
    display_settings.base = address >> 13;
    display_settings.width = 1 << x;
    display_settings.height = 1 << y;
    D_0021DA58 = (u64)(address >> 8) | ((u64)(1 << shift) << 14) | ((u64)x << 26) | ((u64)y << 30) | ((u64)1 << 34);
    func_00453630(dma_packet_ptr, 0xF0);
    dma_packet_ptr[0] = 0x1000000E;
    dma_packet_ptr[1] = 0;
    dma_packet_ptr[2] = 0;
    dma_packet_ptr[3] = 0x5000000E;
    dma_packet_ptr += 4;
    packet = (u64 *)dma_packet_ptr;
    packet[0] = 0x1000000000000008L;
    packet[1] = 0xE;
    dma_packet_ptr = dma_packet_ptr + 4;
    setup = (u64 *)dma_packet_ptr;
    func_00138AA0(setup, display_settings.f164, display_settings.width, display_settings.height, 3, 0);
    ((FrameRegister *)setup)->base = display_settings.base;
    if (alternate == 0) {
        setup[2] = (u64)display_settings.depthBase | ((u64)(display_settings.depthFormat & 0xF) << 24);
    } else {
        s32 bits = x + y;
        if (bits > 16) {
            bits = 16;
        }
        setup[2] = (u64)((address - (4 << bits)) >> 13) | ((u64)(display_settings.depthFormat & 0xF) << 24);
    }
    dma_packet_ptr += 0x20;
    packet = (u64 *)dma_packet_ptr;
    packet[0] = 0x1000000000000001L;
    packet[1] = 0xE;
    packet[2] = 0x30003;
    packet[3] = 0x47;
    packet[4] = 0x4400000000008001L;
    packet[5] = 0x4410;
    packet[6] = 0x106;
    packet[7] = value;
    packet[8] = (u64)(0x8000 - display_settings.width * 8) | ((u64)(0x8000 - display_settings.height * 8) << 16);
    packet[9] = (u64)(display_settings.width * 8 + 0x8000) | ((u64)(display_settings.height * 8 + 0x7FF0) << 16);
    dma_packet_ptr += 0x14;
}
