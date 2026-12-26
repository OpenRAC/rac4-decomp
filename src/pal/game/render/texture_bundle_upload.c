#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"

typedef struct TexImage {
    s32 pad0[2];
    s32 width;
    s32 height;
    s32 pad10[4];
    u8 clut[0x400];
    u8 pixels[1];
} TexImage;

extern void sce_gs_set_def_load_image(void *, s16, s16, s16, s32, s32, s16, s16);
extern void flush_cache(s32);
extern int sceGsExecLoadImage(u64 *p1, u64 *p2);
extern void graphics_wait_paths_idle(s32, s32);

/* Uploads each CLUT and image of a texture bundle to GS memory, writes one packed TEX0 word per image
 * to out and returns the next free texture base. */
s32 texture_bundle_upload(s32 tbp, s32 cbp, s32 *bundle, s32 *countp, u64 *out)
{
    u64 gs[12];
    s32 *offp = bundle;
    s32 i;

    *countp = *offp++;
    for (i = 0; i < *countp;) {
        TexImage *img = (TexImage *)((u8 *)bundle + *offp);
        u8 *clut = img->clut;
        s32 cbp8 = cbp >> 8;
        s32 tbp8;
        s32 tbw;
        s32 lw;

        sce_gs_set_def_load_image(gs, cbp8, 1, 0, 0, 0, 16, 16);
        flush_cache(0);
        tbp8 = tbp >> 8;
        sceGsExecLoadImage(gs, (u64 *)clut);
        cbp += 0x400;
        offp++;
        graphics_wait_paths_idle(0, 0);
        tbw = img->width >> 6;
        lw = 30 - plzcw_asm(img->width);
        if (tbw <= 0) {
            tbw = 1;
        }
        sce_gs_set_def_load_image(gs, tbp8, tbw, 0x1B, 0, 0, img->width, img->height);
        flush_cache(0);
        sceGsExecLoadImage(gs, (u64 *)img->pixels);
        graphics_wait_paths_idle(0, 0);
        out[i] = (u64)tbp8 | ((u64)tbw << 14) | ((u64)0x1B << 20) | ((u64)lw << 26) | ((u64)lw << 30)
               | ((u64)1 << 34) | ((u64)cbp8 << 37) | ((u64)4 << 61);
        tbp += img->width * img->height * 4;
        i++;
    }
    return tbp;
}
