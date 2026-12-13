#include "common.h"

extern s32 D_001DFD70[];
extern void func_00126E20(s32);
extern void func_00138E08(void *, s16, s16, s16, s32, s32, s16, s16);
extern s32 func_00139130(u64 *, u64 *);
/* PAL 0x131A84 clears the result register on the exit path. */
extern s32 func_00131A08(s32, s32);

extern s32 D_00171DB8[], D_0021DEF4, D_001D3FC0[], D_L10_0023CC00[];
extern s16 D_00206AC0[];
extern s64 D_00171570[], D_00171600[], D_00171770[], D_001717E0[];
extern s32 D_0021DAB0;
extern s32 D_0021DAB4;
extern u64 D_L10_002405C0[];
extern void func_004590E8(s32, s32, s32, s32, s32, s32);
extern void func_00447FC8(void);
extern void func_00459430(void);
extern void func_00459CE0(s32);
extern void func_00459408(void);
extern void func_00453E20(void *, s32, s32);
extern void func_L00_006F55A8(void);
enum { KiB = 1024 };

static __inline__ void set_buffer_offsets(s32 depth, s32 back) {
    D_001DFD70[0] = 0;
    D_001DFD70[2] = depth;
    D_001DFD70[1] = back;
    D_001DFD70[3] = 2816 * KiB;
}

/* Set up the frame buffers and drawing bounds. The optional block clears VRAM in 32 x 32 tiles. */
void func_L10_00508388(s32 init) {
    u64 packet[12];
    s32 i, tiles;
    enum { formatShift = 24 };

    func_00126E20(0);
    if (D_00171DB8[0] == 1) {
        set_buffer_offsets(1024 * KiB, 1920 * KiB);
        func_004590E8(512, 448, 512, 512, 4, 0);
    } else if (D_0021DEF4) {
        set_buffer_offsets(1120 * KiB, 1952 * KiB);
        func_004590E8(512, 416, 640, 448, 0, 0);
    } else {
        set_buffer_offsets(1120 * KiB, 1952 * KiB);
        func_004590E8(512, 416, 512, 448, 0, 0);
    }

    /* Frame and texture buffer offsets in bytes. */
    D_001DFD70[4] = D_001DFD70[3];
    D_001DFD70[5] = D_001DFD70[4] + 0x100;
    D_001DFD70[6] = D_001DFD70[5] + 0x400;
    D_001DFD70[7] = D_001DFD70[6] + 0x800;
    D_001DFD70[8] = D_001DFD70[7] + 0x800;
    D_001DFD70[9] = D_001DFD70[8] + 0x800;
    D_001DFD70[10] = D_001DFD70[9] + 0x800;
    D_001DFD70[11] = D_001DFD70[10] + 0xc00;

    /* Viewport size and the two corners in 12.4 fixed point. */
    D_001D3FC0[0] = D_00206AC0[168];
    D_001D3FC0[1] = D_00206AC0[169];
    D_001D3FC0[2] = D_001D3FC0[0] >> 1;
    D_001D3FC0[3] = D_001D3FC0[1] >> 1;
    D_001D3FC0[4] = (2048 - D_001D3FC0[2]) << 4;
    D_001D3FC0[5] = (2048 - D_001D3FC0[3]) << 4;
    D_001D3FC0[6] = (2048 + D_001D3FC0[2]) << 4;
    D_001D3FC0[7] = (2048 + D_001D3FC0[3]) << 4;
    func_00447FC8();
    D_L10_0023CC00[144] = 0;
    D_L10_0023CC00[146] = 0;
    D_L10_0023CC00[145] = D_001D3FC0[0] - 1;
    D_L10_0023CC00[147] = D_001D3FC0[1] - 1;

    /* Both drawing contexts use the same frame and depth buffers. */
    D_00171570[2] = ((s64)D_001DFD70[1] >> 13) | ((s64)(D_001D3FC0[0] >> 6) << 16);
    D_00171570[4] = ((s64)D_001DFD70[1] >> 13) | ((s64)(D_001D3FC0[0] >> 6) << 16);
    D_00171570[6] = (D_001DFD70[2] >> 13) | (1 << formatShift);
    D_00171570[8] = (D_001DFD70[2] >> 13) | (1 << formatShift);
    D_00171570[10] = D_001D3FC0[4] | ((s64)D_001D3FC0[5] << 32);
    D_00171570[12] = D_001D3FC0[4] | ((s64)D_001D3FC0[5] << 32);
    D_00171600[2] = ((s64)D_L10_0023CC00[145] << 16) | ((s64)D_L10_0023CC00[147] << 48);
    D_00171600[4] = ((s64)D_L10_0023CC00[145] << 16) | ((s64)D_L10_0023CC00[147] << 48);
    D_001717E0[0] = D_00171770[0] = D_00171570[6] | ((s64)1 << 32);

    if (init) {
        D_0021DAB0 = D_001DFD70[11];
        D_0021DAB4 = D_001DFD70[11];
        func_00126E20(0);
        func_00131A08(0, 0);
        func_00126E20(0);
        func_00459430();
        func_00459CE0(0);
        func_00126E20(0);
        func_00131A08(0, 0);
        func_00459408();
        func_00453E20(D_L10_002405C0, 0, 4096);
        tiles = (D_00206AC0[172] * D_00206AC0[173]) >> 10;
        for (i = 0; i < tiles; i++) {
            func_00138E08(packet, i << 4, 1, 0, 0, 0, 32, 32);
            func_00126E20(0);
            func_00139130(packet, D_L10_002405C0);
            func_00131A08(0, 0);
        }
    }
    func_L00_006F55A8();
}
