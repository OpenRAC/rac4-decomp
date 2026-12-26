/* Ported from func_L02_0030FF48 in OpenRAC rac3-decomp (src/levels/shared/L02_0030FA80.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef struct WaterSurface {
    s32 texture_index;
    u8 pad04[0x20];
    f32 f24;
    u8 pad28[0xB];
    u8 b33;
    u8 pad34[3];
    u8 b37;
    u8 pad38;
    u8 is_additive;
    u8 b3A;
    u8 b3B;
    u8 b3C;
    u8 pad3D[0x23];
    f32 f60;
    s8 c64;
    s8 c65;
    s8 c66;
    s8 c67;
    s8 c68;
    s8 c69;
    u8 b6A;
} WaterSurface;
typedef unsigned long UL_0030FF48;

extern UL_0030FF48 water_surface_gs_state_list[];
extern s32 water_surface_gs_state_qwc;
extern s32 water_surface_mip_level_count;
extern s32 water_surface_mip_tbp_low;
extern s32 water_surface_mip_tbp_high;
extern f32 D_0023C9C0[];
extern s64 func_L00_005AFBE8(s32, s32);
extern f32 fast_log2(f32);

/* Builds the GS register list for drawing a water surface, including its mipmap settings, and
   records its length. */
void water_surface_build_gs_state(WaterSurface *surface) {
    s32 count;
    s32 mask;
    UL_0030FF48 v;
    UL_0030FF48 t;
    f32 r;

    count = 0;
    water_surface_gs_state_list[count++] = 0x1000000000008000UL;
    water_surface_gs_state_list[count++] = 0xE;
    water_surface_gs_state_list[count++] = ((UL_0030FF48)surface->b33 << 32) | (surface->is_additive ? 0x68 : 0x64);
    water_surface_gs_state_list[count++] = 0x42;
    water_surface_gs_state_list[count++] = ((UL_0030FF48)surface->b37 << 32) | 0x64;
    water_surface_gs_state_list[count++] = 0x43;
    water_surface_gs_state_list[count++] = 0x50000;
    water_surface_gs_state_list[count++] = 0x47;
    water_surface_gs_state_list[count++] = 0x51001;
    water_surface_gs_state_list[count++] = 0x48;
    water_surface_gs_state_list[count++] = 0;
    water_surface_gs_state_list[count++] = 8;
    water_surface_gs_state_list[count++] = 0;
    water_surface_gs_state_list[count++] = 9;
    water_surface_gs_state_list[count++] = 0x60;
    water_surface_gs_state_list[count++] = 0x15;
    water_surface_gs_state_list[count++] = surface->b3A | ((UL_0030FF48)surface->b3B << 8) | ((UL_0030FF48)surface->b3C << 16);
    water_surface_gs_state_list[count++] = 0x3D;
    water_surface_mip_level_count = 0;
    water_surface_mip_tbp_low = 0;
    water_surface_mip_tbp_high = 0;
    mask = 0;
    if (surface->texture_index >= 0) {
        v = func_L00_005AFBE8(surface->texture_index + 0x62, 1);
        mask = 1 << (s32)((v >> 26) & 0xF);
        t = (v >> 14) & 0x3F;
        if (surface->c64 >= 0) {
            water_surface_mip_level_count = 1;
            t = (t + 1) >> 1;
            water_surface_mip_tbp_low |= (s32)t << 14;
            if (surface->c65 >= 0) {
                water_surface_mip_level_count = 2;
                t = (t + 1) >> 1;
                if (surface->c66 >= 0) {
                    water_surface_mip_level_count = 3;
                    t = (t + 1) >> 1;
                    if (surface->c67 >= 0) {
                        t = (t + 1) >> 1;
                        water_surface_mip_tbp_high |= (s32)t << 14;
                        water_surface_mip_level_count = 4;
                        if (surface->c68 >= 0) {
                            water_surface_mip_level_count = 5;
                            if (surface->c69 >= 0) {
                                water_surface_mip_level_count = 6;
                            }
                        }
                    }
                }
            }
        }
    }
    if (water_surface_mip_level_count > 0) {
        s32 sel;
        UL_0030FF48 w;
        UL_0030FF48 c;
        r = fast_log2(surface->f24 * D_0023C9C0[0x84] * 1024.0f /
                          ((f32)mask * D_0023C9C0[0x2C] * D_0023C9C0[0x28]));
        w = (UL_0030FF48)(s32)((surface->f60 - r) * 16.0f) << 32;
        sel = surface->b6A ? 5 : 4;
        c = ((UL_0030FF48)sel << 6) | 0x20;
        water_surface_gs_state_list[count++] = ((UL_0030FF48)water_surface_mip_level_count << 2) | c | w;
        water_surface_gs_state_list[count++] = 0x14;
    } else {
        water_surface_gs_state_list[count++] = 0x60;
        water_surface_gs_state_list[count++] = 0x14;
    }
    water_surface_gs_state_list[0] |= (count >> 1) - 1;
    water_surface_gs_state_qwc = count >> 1;
}
