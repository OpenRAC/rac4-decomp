#include "pal/texture_bank.h"

extern u64 D_L41_00248620[];
u8 D_L41_0021EA00[8] = PAL_TEXTURE_INDEX_INITIALIZER;

/* Reads a texture bank's header and data from disc into one of two slots, uploads each image to
   GS memory and records its texture registers. */
void func_L41_004EA0A0(s32 id, s32 which)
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
        ((Regs *)D_L41_00248620)[i].tex0 = tex0;
        D_L41_00248620[i * 3 + 1] = 0xFFA0000000E0;
        D_L41_00248620[i * 3 + 2] = 0x40000400004000;
        tbp += img->width * img->height * 4;
        i++;
    }
    finish_texture_bank(id, bundle, D_L41_0021EA00);
}
