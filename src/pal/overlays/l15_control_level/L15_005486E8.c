#include "pal/texture_bank.h"

extern u64 D_L15_002665E0[];
u8 D_L15_0021EA40[8] = PAL_TEXTURE_INDEX_INITIALIZER;

/* Reads texture bank id from disc into buffer slot which (0 or 1), uploads every image and its
   palette to video memory and records each texture register value. */
void func_L15_005486E8(s32 id, s32 which)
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
        ((Regs *)D_L15_002665E0)[i].tex0 = tex0;
        D_L15_002665E0[i * 3 + 1] = 0xFFA0000000E0;
        D_L15_002665E0[i * 3 + 2] = 0x40000400004000;
        tbp += img->width * img->height * 4;
        i++;
    }
    finish_texture_bank(id, bundle, D_L15_0021EA40);
}
