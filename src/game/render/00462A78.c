#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 D_001DFCF0[];
extern s32 vram_alloc_ptr, vram_alloc_base;
typedef struct { u8 pad[0x3EDC]; s32 f3EDC; } Gs;
extern Gs D_0026B0C0;
extern u64 D_003D8360[];
extern s32 func_00138E08(void *, s16, s16, s16, s32, s32, s16, s16);
extern s32 func_00126E20(s32);
extern s32 sceGsExecLoadImage(u64 *, u64 *);
extern s32 func_00131A08(s32, s32);

/* Uploads textures from base to GS memory: image_count entries (8-bit, 16-bit or 32-bit, chosen by
 * the entry's pixel format) at consecutive blocks, then indexed_count PSMT8H images from a second
 * VRAM base, and last a small fixed 32-bit image. Each entry is four words: format,
 * height << 16 | width and two data offsets. */
void func_00462A78(u8 *base, s32 image_count, s32 indexed_count, s32 *entry) {
    u8 buf[0x60];
    s32 vram_start, high_vram, i, j;

    vram_start = D_001DFCF0[11];
    vram_alloc_ptr = vram_start;
    vram_alloc_base = vram_start;
    for (i = 0; i < image_count; i++, entry += 4) {
        u8 *pixels = base + entry[3];
        s32 width = entry[1] & 0xFFFF;
        s32 height = entry[1] >> 16;
        s32 vram_addr = vram_alloc_ptr;
        if (entry[0] == 0x13) {
            s32 one = 1;
            s32 t = width >> 6;
            s32 size;
            if (t == 0) t = one;
            func_00138E08(buf, vram_addr >> 8, t, 0x13, 0, 0, width, height);
            size = width * height;
            if (size <= 0xFF) size = 0x100;
            vram_alloc_ptr += size;
        } else if (entry[0] == 2) {
            func_00138E08(buf, vram_addr >> 8, 1, 2, 0, 0, 0x10, 0x10);
            vram_alloc_ptr += 0x200;
        } else if (entry[0] == 0) {
            func_00138E08(buf, vram_addr >> 8, 1, 0, 0, 0, 0x10, 0x10);
            vram_alloc_ptr += 0x400;
        }
        func_00126E20(0);
        sceGsExecLoadImage((u64 *)buf, (u64 *)pixels);
        func_00131A08(0, 0);
    }
    high_vram = D_001DFCF0[17];
    vram_alloc_base = vram_alloc_ptr;
    if (indexed_count > 0) {
        j = indexed_count;
        do {
            s32 width = entry[1] & 0xFFFF;
            s32 height = entry[1] >> 16;
            u8 *pixels = base + entry[2];
            s32 t = width >> 6;
            if (t == 0) t = 1;
            func_00138E08(buf, high_vram >> 8, t, 0x1B, 0, 0, width, height);
            j--;
            entry += 4;
            high_vram += width * height * 4;
            func_00126E20(0);
            sceGsExecLoadImage((u64 *)buf, (u64 *)pixels);
            func_00131A08(0, 0);
        } while (j != 0);
    }
    vram_start = vram_alloc_ptr;
    D_0026B0C0.f3EDC = vram_start;
    func_00138E08(buf, vram_start >> 8, 1, 0, 0, 0, 8, 8);
    vram_alloc_ptr += 0x100;
    func_00126E20(0);
    sceGsExecLoadImage((u64 *)buf, D_003D8360);
    func_00131A08(0, 0);
    vram_alloc_base = vram_alloc_ptr;
}
