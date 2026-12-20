#include "common.h"

extern void func_00126E20(s32);
extern int func_00131A08(s32, s32);
extern void func_00138E08(void *, s32, s32, s32, s32, s32, s32, s32);
extern void func_00139130(void *, void *);
extern void func_00447988(void);
extern void func_004588D0(s32, s32, s32, s32, s32, s32);
extern void func_00459408(void);
extern void func_00459430(void);
extern void func_004594C8(s32);
extern void func_L00_00733B40(void);
extern void func_00453608(void *, s32, s32);

extern s32 D_00171D38[];
extern s32 D_001DFCF0[];
extern s32 D_001D3F40[];
extern s16 D_00206A40[];
extern s32 D_0023FE40[];
extern s64 D_001714F0[];
extern s64 D_00171580[];
extern s64 D_00171760[];
extern s64 D_001716F0[];
extern s32 D_0021DA34;
extern char D_00240000[];
s32 D_0021DE6C = 0;
s32 D_0021DA30 = 0;

/* Configure the frame buffers and optionally clear the display tiles. */
void func_L01_005472E0(s32 clear)
{
    s64 packet[12];
    s32 base, i, count;
    s64 frame, depth;

    func_00126E20(0);
    if (D_00171D38[0] == 1) {
        D_001DFCF0[2] = 0x100000;
        D_001DFCF0[1] = 0x1E0000;
        D_001DFCF0[3] = 0x2C0000;
        D_001DFCF0[0] = 0;
        func_004588D0(0x200, 0x1C0, 0x200, 0x200, 4, 0);
    } else if (D_0021DE6C) {
        D_001DFCF0[2] = 0x118000;
        D_001DFCF0[1] = 0x1E8000;
        D_001DFCF0[3] = 0x2C0000;
        D_001DFCF0[0] = 0;
        func_004588D0(0x200, 0x1A0, 0x280, 0x1C0, 0, 0);
    } else {
        D_001DFCF0[2] = 0x118000;
        D_001DFCF0[1] = 0x1E8000;
        D_001DFCF0[3] = 0x2C0000;
        D_001DFCF0[0] = 0;
        func_004588D0(0x200, 0x1A0, 0x200, 0x1C0, 0, 0);
    }
    base = D_001DFCF0[3];
    D_001DFCF0[4] = base;
    D_001DFCF0[5] = base + 0x100;
    D_001DFCF0[6] = base + 0x500;
    D_001DFCF0[7] = base + 0xD00;
    D_001DFCF0[8] = base + 0x1500;
    D_001DFCF0[9] = base + 0x1D00;
    D_001DFCF0[10] = base + 0x2500;
    D_001DFCF0[11] = base + 0x3100;
    D_001D3F40[0] = D_00206A40[0xA8];
    D_001D3F40[1] = D_00206A40[0xA9];
    D_001D3F40[2] = D_001D3F40[0] >> 1;
    D_001D3F40[3] = D_001D3F40[1] >> 1;
    D_001D3F40[4] = (0x800 - D_001D3F40[2]) << 4;
    D_001D3F40[5] = (0x800 - D_001D3F40[3]) << 4;
    D_001D3F40[6] = (D_001D3F40[2] + 0x800) << 4;
    D_001D3F40[7] = (D_001D3F40[3] + 0x800) << 4;
    func_00447988();

    /* Register packing adapted from rac3-decomp func_L39_00587A30. */
    D_0023FE40[0x90] = 0;
    D_0023FE40[0x91] = D_001D3F40[0] - 1;
    D_0023FE40[0x92] = 0;
    D_0023FE40[0x93] = D_001D3F40[1] - 1;
    frame = ((s64)D_001DFCF0[1] >> 13) | ((s64)(D_001D3F40[0] >> 6) << 16);
    D_001714F0[2] = frame;
    depth = (D_001DFCF0[2] >> 13) | 0x1000000;
    D_001714F0[4] = frame;
    D_001714F0[10] = D_001D3F40[4] | ((s64)D_001D3F40[5] << 32);
    D_001714F0[6] = depth;
    D_001714F0[8] = depth;
    D_001714F0[12] = D_001D3F40[4] | ((s64)D_001D3F40[5] << 32);
    D_00171580[2] = ((s64)D_0023FE40[0x91] << 16) | ((s64)D_0023FE40[0x93] << 48);
    D_00171580[4] = ((s64)D_0023FE40[0x91] << 16) | ((s64)D_0023FE40[0x93] << 48);
    D_001716F0[0] = depth | ((s64)0x8000 << 17);
    D_00171760[0] = depth | ((s64)0x8000 << 17);
    if (clear) {
        D_0021DA34 = D_0021DA30 = D_001DFCF0[11];
        func_00126E20(0);
        func_00131A08(0, 0);
        func_00126E20(0);
        func_00459430();
        func_004594C8(0);
        func_00126E20(0);
        func_00131A08(0, 0);
        func_00459408();
        func_00453608(D_00240000 + 0x3800, 0, 0x1000);
        count = (D_00206A40[0xAC] * D_00206A40[0xAD]) >> 10;
        for (i = 0; i < count; i++) {
            func_00138E08(packet, (s16)(i << 4), 1, 0, 0, 0, 0x20, 0x20);
            func_00126E20(0);
            func_00139130(packet, D_00240000 + 0x3800);
            func_00131A08(0, 0);
        }
    }
    func_L00_00733B40();
}
