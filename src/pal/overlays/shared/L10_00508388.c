#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

extern s32 D_001DFD70[];
extern void func_00126E20(s32);
extern void func_00138E08(void *, s16, s16, s16, s32, s32, s16, s16);
extern s32 sceGsExecLoadImage(u64 *, u64 *);
/* PAL 0x131A84 clears the result register on the exit path. */
extern s32 func_00131A08(s32, s32);

extern s32 D_00171DB8[], progressive_scan, screen_info[], D_L10_0023CC00[];
extern s16 display_settings[];
extern s64 D_00171570[], D_00171600[], D_00171770[], D_001717E0[];
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
extern u64 D_L10_002405C0[];
extern void func_004590E8(s32, s32, s32, s32, s32, s32);
extern void func_00447FC8(void);
extern void func_00459430(void);
extern void func_00459CE0(s32);
extern void func_00459408(void);
extern void fill_words(void *, s32, s32);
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
    } else if (progressive_scan) {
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
    screen_info[0] = display_settings[168];
    screen_info[1] = display_settings[169];
    screen_info[2] = screen_info[0] >> 1;
    screen_info[3] = screen_info[1] >> 1;
    screen_info[4] = (2048 - screen_info[2]) << 4;
    screen_info[5] = (2048 - screen_info[3]) << 4;
    screen_info[6] = (2048 + screen_info[2]) << 4;
    screen_info[7] = (2048 + screen_info[3]) << 4;
    func_00447FC8();
    D_L10_0023CC00[144] = 0;
    D_L10_0023CC00[146] = 0;
    D_L10_0023CC00[145] = screen_info[0] - 1;
    D_L10_0023CC00[147] = screen_info[1] - 1;

    /* Both drawing contexts use the same frame and depth buffers. */
    D_00171570[2] = ((s64)D_001DFD70[1] >> 13) | ((s64)(screen_info[0] >> 6) << 16);
    D_00171570[4] = ((s64)D_001DFD70[1] >> 13) | ((s64)(screen_info[0] >> 6) << 16);
    D_00171570[6] = (D_001DFD70[2] >> 13) | (1 << formatShift);
    D_00171570[8] = (D_001DFD70[2] >> 13) | (1 << formatShift);
    D_00171570[10] = screen_info[4] | ((s64)screen_info[5] << 32);
    D_00171570[12] = screen_info[4] | ((s64)screen_info[5] << 32);
    D_00171600[2] = ((s64)D_L10_0023CC00[145] << 16) | ((s64)D_L10_0023CC00[147] << 48);
    D_00171600[4] = ((s64)D_L10_0023CC00[145] << 16) | ((s64)D_L10_0023CC00[147] << 48);
    D_001717E0[0] = D_00171770[0] = D_00171570[6] | ((s64)1 << 32);

    if (init) {
        vram_alloc_ptr = D_001DFD70[11];
        vram_alloc_base = D_001DFD70[11];
        func_00126E20(0);
        func_00131A08(0, 0);
        func_00126E20(0);
        func_00459430();
        func_00459CE0(0);
        func_00126E20(0);
        func_00131A08(0, 0);
        func_00459408();
        fill_words(D_L10_002405C0, 0, 4096);
        tiles = (display_settings[172] * display_settings[173]) >> 10;
        for (i = 0; i < tiles; i++) {
            func_00138E08(packet, i << 4, 1, 0, 0, 0, 32, 32);
            func_00126E20(0);
            sceGsExecLoadImage(packet, D_L10_002405C0);
            func_00131A08(0, 0);
        }
    }
    func_L00_006F55A8();
}
