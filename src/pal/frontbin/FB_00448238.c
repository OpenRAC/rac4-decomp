/* cflags: -O2 -G8 */
#include "common.h"
#include "pal/display_setup.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern Clip D_002370C0;
extern u64 D_0023AA80[];
extern void func_FB_00458990(s32, s32, s32, s32, s32, s32);
extern void func_FB_00447870(void);
extern void func_FB_004594F0(void);
extern void func_FB_00459588(s32);
extern void func_FB_004594C8(void);
extern void func_FB_004536C8(void *, s32, s32);
extern void func_FB_004F90D8(void);

/* Configure the frontend display and optionally clear the drawing buffers. */
void func_FB_00448238(s32 clear)
{
    s32 w, h, i, count;
    u64 image[12];

    func_00126E20(0);
    if (D_00171DB8[0] == 1) {
        D_001DFD70[0] = 0;
        D_001DFD70[2] = 0x100000;
        D_001DFD70[1] = 0x1E0000;
        D_001DFD70[3] = 0x2C0000;
        func_FB_00458990(512, 448, 512, 512, 4, 0);
    } else if (progressive_scan) {
        D_001DFD70[0] = 0;
        D_001DFD70[2] = 0x118000;
        D_001DFD70[1] = 0x1E8000;
        D_001DFD70[3] = 0x2C0000;
        func_FB_00458990(512, 416, 640, 448, 0, 0);
    } else {
        D_001DFD70[0] = 0;
        D_001DFD70[2] = 0x118000;
        D_001DFD70[1] = 0x1E8000;
        D_001DFD70[3] = 0x2C0000;
        func_FB_00458990(512, 416, 512, 448, 0, 0);
    }

    D_001DFD70[4] = D_001DFD70[3];
    D_001DFD70[5] = D_001DFD70[3] + 0x100;
    D_001DFD70[6] = D_001DFD70[3] + 0x500;
    D_001DFD70[7] = D_001DFD70[3] + 0xD00;
    D_001DFD70[8] = D_001DFD70[3] + 0x1500;
    D_001DFD70[9] = D_001DFD70[3] + 0x1D00;
    D_001DFD70[10] = D_001DFD70[3] + 0x2500;
    D_001DFD70[11] = D_001DFD70[3] + 0x3100;

    w = display_settings.width;
    h = display_settings.height;
    screen_info[0] = w;
    screen_info[1] = h;
    screen_info[2] = w >> 1;
    screen_info[3] = h >> 1;
    screen_info[4] = (2048 - screen_info[2]) << 4;
    screen_info[5] = (2048 - screen_info[3]) << 4;
    screen_info[6] = (2048 + screen_info[2]) << 4;
    screen_info[7] = (2048 + screen_info[3]) << 4;

    func_FB_00447870();
    D_002370C0.left = 0;
    D_002370C0.right = screen_info[0] - 1;
    D_002370C0.top = 0;
    D_002370C0.bottom = screen_info[1] - 1;

    D_00171570[4] = D_00171570[2] = ((s64)D_001DFD70[1] >> 13) | ((u64)(screen_info[0] >> 6) << 16);
    D_00171570[8] = D_00171570[6] = (D_001DFD70[2] >> 13) | 0x1000000;
    D_00171570[10] = (u64)screen_info[4] | ((u64)screen_info[5] << 32);
    D_00171570[12] = (u64)screen_info[4] | ((u64)screen_info[5] << 32);
    D_00171600[2] = ((u64)D_002370C0.right << 16) | ((u64)D_002370C0.bottom << 48);
    D_00171600[4] = ((u64)D_002370C0.right << 16) | ((u64)D_002370C0.bottom << 48);
    D_001717E0[0] = D_00171770[0] = D_00171570[6] | ((u64)1 << 32);

    if (clear) {
        vram_alloc_base = vram_alloc_ptr = D_001DFD70[11];
        func_00126E20(0);
        func_00131A08(0, 0);
        func_00126E20(0);
        func_FB_004594F0();
        func_FB_00459588(0);
        func_00126E20(0);
        func_00131A08(0, 0);
        func_FB_004594C8();
        func_FB_004536C8(D_0023AA80, 0, 0x1000);
        count = (display_settings.bufferWidth * display_settings.bufferHeight) >> 10;
        for (i = 0; i < count; i++) {
            func_00138E08(image, i << 4, 1, 0, 0, 0, 32, 32);
            func_00126E20(0);
            sceGsExecLoadImage(image, D_0023AA80);
            func_00131A08(0, 0);
        }
    }
    func_FB_004F90D8();
}
