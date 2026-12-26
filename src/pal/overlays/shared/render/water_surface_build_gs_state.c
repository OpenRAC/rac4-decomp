#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_02.h"
#include "names/pal/levels.h"

typedef struct WaterSurface {
    s32 texture_index;
    u8 pad4[0x24 - 0x4];
    f32 f24;
    u8 pad28[0x33 - 0x28];
    u8 f33;
    u8 pad34[0x37 - 0x34];
    u8 f37;
    u8 pad38;
    u8 is_additive;
    u8 f3A;
    u8 f3B;
    u8 f3C;
    u8 pad3D[0x60 - 0x3D];
    f32 f60;
    s8 c64;
    s8 c65;
    s8 c66;
    s8 c67;
    s8 c68;
    s8 c69;
    u8 f6A;
} WaterSurface;

typedef struct Type2 {
    u8 pad0[0xA0];
    f32 fA0;
    u8 padA4[0xB0 - 0xA4];
    f32 fB0;
    u8 padB4[0x210 - 0xB4];
    f32 f210;
} Type2;

extern u64 texture_cache_get_tex0(s32, s32);
extern f32 fast_log2(f32);
extern u64 water_surface_gs_state_list[];
extern s32 water_surface_gs_state_qwc;
extern s32 water_surface_mip_level_count;
extern s32 water_surface_mip_tbp_low;
extern s32 water_surface_mip_tbp_high;
extern Type2 D_0023CAC0;

/* Builds the GS packet (tag, then data/address pairs) for a texture and its mipmap levels in `water_surface_gs_state_list`. */
void water_surface_build_gs_state(WaterSurface *p)
{
    s32 i;
    s32 size;
    u64 tex;
    u64 w;
    s32 lod;
    s32 n;
    s32 mag;

    water_surface_gs_state_list[0] = 0x1000000000008000;
    water_surface_gs_state_list[1] = 0xE;
    i = 2;
    water_surface_gs_state_list[i++] = ((u64)p->f33 << 32) | (p->is_additive ? 0x68 : 0x64);
    water_surface_gs_state_list[i++] = 0x42;
    water_surface_gs_state_list[i++] = ((u64)p->f37 << 32) | 0x64;
    water_surface_gs_state_list[i++] = 0x43;
    water_surface_gs_state_list[i++] = 0x50000;
    water_surface_gs_state_list[i++] = 0x47;
    water_surface_gs_state_list[i++] = 0x51001;
    water_surface_gs_state_list[i++] = 0x48;
    water_surface_gs_state_list[i++] = 0;
    water_surface_gs_state_list[i++] = 8;
    water_surface_gs_state_list[i++] = 0;
    water_surface_gs_state_list[i++] = 9;
    water_surface_gs_state_list[i++] = 0x60;
    water_surface_gs_state_list[i++] = 0x15;
    water_surface_gs_state_list[i++] = p->f3A | ((u64)p->f3B << 8) | ((u64)p->f3C << 16);
    water_surface_gs_state_list[i++] = 0x3D;
    water_surface_mip_level_count = 0;
    water_surface_mip_tbp_low = 0;
    water_surface_mip_tbp_high = 0;
    size = 0;
    if (p->texture_index >= 0) {
        tex = texture_cache_get_tex0(p->texture_index + 0x62, 1);
        size = 1 << (s32)((tex >> 26) & 0xF);
        w = (tex >> 14) & 0x3F;
        if (p->c64 >= 0) {
            w = (w + 1) >> 1;
            water_surface_mip_level_count = 1;
            water_surface_mip_tbp_low |= (s32)w << 14;
            if (p->c65 >= 0) {
                w = (w + 1) >> 1;
                water_surface_mip_level_count = 2;
                if (p->c66 >= 0) {
                    w = (w + 1) >> 1;
                    water_surface_mip_level_count = 3;
                    if (p->c67 >= 0) {
                        w = (w + 1) >> 1;
                        water_surface_mip_level_count = 4;
                        water_surface_mip_tbp_high |= (s32)w << 14;
                        if (p->c68 >= 0) {
                            water_surface_mip_level_count = 5;
                            if (p->c69 >= 0) {
                                water_surface_mip_level_count = 6;
                            }
                        }
                    }
                }
            }
        }
    }
    if (water_surface_mip_level_count > 0) {
        lod = (s32)((p->f60 - fast_log2(p->f24 * D_0023CAC0.f210 * 1024.0f
                                                 / ((f32)size * D_0023CAC0.fB0 * D_0023CAC0.fA0))) * 16.0f);
        mag = 4;
        if (p->f6A) {
            mag = 5;
        }
        water_surface_gs_state_list[i++] = ((u64)water_surface_mip_level_count << 2) | 0x20 | ((u64)mag << 6) | ((u64)lod << 32);
        water_surface_gs_state_list[i++] = 0x14;
    } else {
        water_surface_gs_state_list[i++] = 0x60;
        water_surface_gs_state_list[i++] = 0x14;
    }
    n = i >> 1;
    water_surface_gs_state_list[0] |= n - 1;
    water_surface_gs_state_qwc = n;
}
