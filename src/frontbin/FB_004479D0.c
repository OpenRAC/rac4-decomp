/* cflags: -O2 -G8 */
#include "common.h"

#include "display_setup.h"
#include "names/core.h"
#include "names/resident_data.h"

extern Clip D_FB_00237040;
extern u64 D_FB_0023AA00[];
extern void func_00457F50(s32, s32, s32, s32, s32, s32);
extern void func_00447008(void);
extern void func_00458AB0(void);
extern void func_00458B48(s32);
extern void func_00458A88(void);
extern void func_00452C88(void *, s32, s32);
extern void func_004F73E8(void);

/* Set the screen dimensions and drawing state, optionally clearing video memory. */
void func_FB_004479D0(s32 clear)
{
    s32 w, h, i, count;
    u64 image[12];

    func_00126E20(0);
    if (D_00171D38[0] == 1) {
        D_001DFCF0[0] = 0;
        D_001DFCF0[2] = 0x100000;
        D_001DFCF0[1] = 0x1E0000;
        D_001DFCF0[3] = 0x2C0000;
        func_00457F50(512, 448, 512, 512, 4, 0);
    } else if (progressive_scan) {
        D_001DFCF0[0] = 0;
        D_001DFCF0[2] = 0x118000;
        D_001DFCF0[1] = 0x1E8000;
        D_001DFCF0[3] = 0x2C0000;
        func_00457F50(512, 416, 640, 448, 0, 0);
    } else {
        D_001DFCF0[0] = 0;
        D_001DFCF0[2] = 0x118000;
        D_001DFCF0[1] = 0x1E8000;
        D_001DFCF0[3] = 0x2C0000;
        func_00457F50(512, 416, 512, 448, 0, 0);
    }

    D_001DFCF0[4] = D_001DFCF0[3];
    D_001DFCF0[5] = D_001DFCF0[3] + 0x100;
    D_001DFCF0[6] = D_001DFCF0[3] + 0x500;
    D_001DFCF0[7] = D_001DFCF0[3] + 0xD00;
    D_001DFCF0[8] = D_001DFCF0[3] + 0x1500;
    D_001DFCF0[9] = D_001DFCF0[3] + 0x1D00;
    D_001DFCF0[10] = D_001DFCF0[3] + 0x2500;
    D_001DFCF0[11] = D_001DFCF0[3] + 0x3100;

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

    func_00447008();
    D_FB_00237040.left = 0;
    D_FB_00237040.right = screen_info[0] - 1;
    D_FB_00237040.top = 0;
    D_FB_00237040.bottom = screen_info[1] - 1;

    D_001714F0[4] = D_001714F0[2] = ((s64)D_001DFCF0[1] >> 13) | ((u64)(screen_info[0] >> 6) << 16);
    D_001714F0[8] = D_001714F0[6] = (D_001DFCF0[2] >> 13) | 0x1000000;
    D_001714F0[10] = (u64)screen_info[4] | ((u64)screen_info[5] << 32);
    D_001714F0[12] = (u64)screen_info[4] | ((u64)screen_info[5] << 32);
    D_00171580[2] = ((u64)D_FB_00237040.right << 16) | ((u64)D_FB_00237040.bottom << 48);
    D_00171580[4] = ((u64)D_FB_00237040.right << 16) | ((u64)D_FB_00237040.bottom << 48);
    D_00171760[0] = D_001716F0[0] = D_001714F0[6] | ((u64)1 << 32);

    if (clear) {
        vram_alloc_base = vram_alloc_ptr = D_001DFCF0[11];
        func_00126E20(0);
        func_00131A08(0, 0);
        func_00126E20(0);
        func_00458AB0();
        func_00458B48(0);
        func_00126E20(0);
        func_00131A08(0, 0);
        func_00458A88();
        func_00452C88(D_FB_0023AA00, 0, 0x1000);
        count = (display_settings.bufferWidth * display_settings.bufferHeight) >> 10;
        for (i = 0; i < count; i++) {
            func_00138E08(image, i << 4, 1, 0, 0, 0, 32, 32);
            func_00126E20(0);
            sceGsExecLoadImage(image, D_FB_0023AA00);
            func_00131A08(0, 0);
        }
    }
    func_004F73E8();
}
