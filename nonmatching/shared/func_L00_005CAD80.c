/* NTSC-U: BYTES 71/488 (21 words differ).
 * Using split addresses recovers the retail extent and matches through +0x160.
 * The final vertex and epilogue differ in scheduling and the texture-global base.
 * Reproduce: venv/Scripts/python.exe -B tools/check_func.py --version us func_L00_005CAD80 nonmatching/shared/func_L00_005CAD80.c --diff
 */
#include "common.h"

typedef struct {
    s16 f0;
    s16 texture;
} Entry;

typedef struct {
    u8 pad0[6];
    u8 width, height;
} Texture;

typedef struct {
    s32 f0;
    u8 pad4[0x10];
    Entry *entries;
    Texture *textures;
} Type1;

extern u32 *D_00222EE0;
extern Type1 D_00244EB0;
extern s32 D_001D3F40[];
extern s64 func_0045EC28(s32);

/* Emit a textured screen rectangle into the graphics command buffer. */
void func_L00_005CAD80(s32 entry, s32 x, s32 y, s32 w, s32 h, s32 alpha) {
    Texture *tex = &D_00244EB0.textures[D_00244EB0.entries[entry].texture];
    s32 width = 1 << tex->width;
    s32 height = 1 << tex->height;
    s64 *packet;
    s64 packed;
    D_00222EE0[0] = 0x10000005;
    D_00222EE0[1] = 0;
    D_00222EE0[2] = 0;
    D_00222EE0[3] = 0x50000005;
    D_00222EE0 += 4;
    packet = (s64 *)D_00222EE0;
    packet[0] = 0x7400000000008001UL;
    packet[1] = 0x05353106;
    packet[2] = func_0045EC28(entry);
    packet[3] = 0x156;
    packet[4] = ((s64)alpha << 24) | 0x7F7F7F;
    packet[5] = 0;
    packed = (s64)(16 * x + D_001D3F40[4] - 8)
           | ((s64)(16 * y + D_001D3F40[5] - 8) << 16)
           | ((s64)D_00244EB0.f0 << 32);
    packet[7] = (height << 20) + (width << 4);
    packet[6] = packed;
    packet[9] = 0;
    packet[8] = (s64)(16 * (x + w) + D_001D3F40[4] - 8)
              | ((s64)(16 * (y + h) + D_001D3F40[5] - 8) << 16)
              | ((s64)D_00244EB0.f0 << 32);
    D_00222EE0 += 20;
}
