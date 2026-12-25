#include "common.h"
#include "pal/texture_bank.h"

extern u64 D_L05_002669E0[];
u8 D_L05_0021EA00[8] = PAL_TEXTURE_INDEX_INITIALIZER;

/* Reads one of two texture banks from disc, uploads each image and its palette to GS memory and
   records the resulting texture register values. `which` picks the bank slot. */
void func_L05_005500E8(s32 id, s32 which)
{
    u64 gs[12];
    s32 *countp;
    u64 *out;
    s32 tbp;
    s32 *bundle;
    s32 cbp;
    s32 *offp;
    s32 i;

#include "pal/texture_bank_selection.inc"
    read_texture_bank_header(id, bundle);
    offp = bundle;
    *countp = *offp++;
    for (i = 0; i < *countp;) {
        TexImage *img = (TexImage *)((u8 *)bundle + *offp);
        u64 tex0 = upload_texture_bank_image(gs, img, tbp, &cbp, &offp);
        out[i] = tex0;
        ((Regs *)D_L05_002669E0)[i].tex0 = tex0;
        D_L05_002669E0[i * 3 + 1] = 0xFFA0000000E0;
        D_L05_002669E0[i * 3 + 2] = 0x40000400004000;
        tbp += img->width * img->height * 4;
        i++;
    }
    finish_texture_bank(id, bundle, D_L05_0021EA00);
}
