#include "common.h"
#include "pal/texture_bank.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern u64 slot_texture_registers[];
u8 D_L01_0021EB80[8] = PAL_TEXTURE_INDEX_INITIALIZER;

/* Loads texture bank id into one of two slots (chosen by the second argument): reads it from
   disc, uploads each image and its palette to VRAM and records the texture register values. */
void texture_bank_load_to_slot(s32 id, s32 which)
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
        ((Regs *)slot_texture_registers)[i].tex0 = tex0;
        slot_texture_registers[i * 3 + 1] = 0xFFA0000000E0;
        slot_texture_registers[i * 3 + 2] = 0x40000400004000;
        tbp += img->width * img->height * 4;
        i++;
    }
    finish_texture_bank(id, bundle, D_L01_0021EB80);
}
