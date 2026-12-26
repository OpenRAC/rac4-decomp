#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 count;
    s32 ids[40];
    s32 starts[40];
    s32 slots[40];
    s32 addresses[40];
    s32 flags[40];
} ClassStack;

typedef struct {
    s32 unused[2];
    s32 width;
    s32 height;
    s32 f10;
    s32 unused14[2];
    s32 format;
    u8 clut[0x400];
    u8 data[1];
} TextureFile;

typedef struct {
    u32 unused;
    s16 width;
    s16 height;
    s16 format;
    s16 base;
    s16 palette;
    s16 unusedE;
} TextureRecord;

extern u8 moby_class_slot[];
extern ClassStack extra_class_stack;
extern s32 extra_class_count;
extern s32 D_00221400;
typedef struct {
    s32 next;
} Vram;
extern Vram vram_alloc_base;
extern s32 vram_alloc_ptr;
extern u32 moby_texture_data_addresses[];
extern s32 D_002469F0[];
extern u8 D_00247160[];
typedef struct {
    s32 unused[11];
    s32 f2C;
} VramLayout;
extern VramLayout vram_layout;
extern u64 streamed_bank_state_full[];
extern u64 streamed_texture_regs[][3];
u8 D_0021F0C0 = 0;

extern void packet_wait_flags(s32);
extern void fill_words(void *, s32, s32);
extern void texture_swizzle_in_gs(void *, s32, s32, s32);
extern void sce_gs_set_def_load_image(void *, s16, s16, s16, s32, s32, s16, s16);
extern void flush_cache(s32);
extern s32 sceGsExecLoadImage(void *, void *);
extern void graphics_wait_paths_idle(s32, s32);
extern void moby_class_register_slot(void *, void *, void *, s32);

/* Registers an extra object class on top of the level's own unless it is already registered: saves the state
   needed to undo it when asked, uploads its textures when given, and registers it. Without textures, modes 1 to
   3 use ready-made texture entries. */
void moby_extra_class_register(s32 class_id, void *class_data, s32 *textures, s32 mode, s32 temp)
{
    u8 head[16] __attribute__((aligned(16)));
    TextureRecord rows[15];
    u8 packet[96];
    s32 *offsets;
    TextureFile *tex;
    TextureRecord *row;
    s32 i, count, slot;

    if (moby_class_slot[class_id] != 255) {
        return;
    }
    if (temp) {
        if (extra_class_stack.count >= 40) {
            return;
        }
        packet_wait_flags(1);
        extra_class_stack.ids[extra_class_stack.count] = class_id;
        extra_class_stack.starts[extra_class_stack.count] = extra_class_count;
        extra_class_stack.slots[extra_class_stack.count] = D_00221400;
        extra_class_stack.addresses[extra_class_stack.count] = vram_alloc_base.next;
        extra_class_stack.flags[extra_class_stack.count] = 0;
        extra_class_stack.count++;
    }
    slot = D_00221400;
    fill_words(head, -1, 0x10);
    if (textures) {
        offsets = textures;
        count = *offsets++;
        for (i = 0; i < count; i++, offsets++) {
            s32 amount;
            row = &rows[i];
            tex = (TextureFile *)((u8 *)textures + *offsets);
            head[i] = D_00221400;
            moby_texture_data_addresses[D_00221400] = (u32)tex->data;
            moby_texture_data_addresses[D_00221400] += (30 - plzcw_asm(tex->width)) << 28;
            texture_swizzle_in_gs(tex->data, tex->f10, tex->width, tex->height);
            if (tex->format >= 2) {
                texture_swizzle_in_gs(tex->data + tex->width * tex->height, tex->f10, tex->width >> 1, tex->height >> 1);
            }
            if (D_00221400 < 256) {
                D_00221400++;
            }
            row->width = tex->width;
            row->height = tex->height;
            row->format = tex->format;
            row->format = row->format < 4 ? row->format : 3;
            sce_gs_set_def_load_image(packet, vram_alloc_base.next >> 8, 1, 0, 0, 0, 16, 16);
            flush_cache(0);
            sceGsExecLoadImage(packet, tex->clut);
            graphics_wait_paths_idle(0, 0);
            row->base = (vram_alloc_base.next - vram_layout.f2C) >> 8;
            vram_alloc_base.next += 0x400;
            if (tex->format >= 3) {
                sce_gs_set_def_load_image(packet, vram_alloc_base.next >> 8, 1, 19, 0, 0, tex->width >> 2, tex->height >> 2);
                flush_cache(0);
                {
                    s32 size = tex->width * tex->height;
                    sceGsExecLoadImage(packet, tex->data + ((size * 5) >> 2));
                }
                graphics_wait_paths_idle(0, 0);
                row->palette = (vram_alloc_base.next - vram_layout.f2C) >> 8;
                row->unusedE = 0;
                amount = (tex->width * tex->height) >> 4;
                if (amount < 256) {
                    amount = 256;
                }
                vram_alloc_base.next += amount;
            }
        }
        vram_alloc_ptr = vram_alloc_base.next;
    } else if (mode) {
        if (mode == 1) {
            s32 j;
            for (j = 0; j < 2; j++) {
                streamed_texture_regs[j][0] = streamed_bank_state_full[9 + j];
            }
        } else if (mode == 2) {
            s32 j;
            for (j = 0; j < 2; j++) {
                streamed_texture_regs[j][0] = streamed_bank_state_full[12 + j];
            }
        } else if (mode == 3) {
            s32 j;
            for (j = 0; j < 3; j++) {
                streamed_texture_regs[j][0] = streamed_bank_state_full[15 + j];
            }
        }
        {
            s32 k;
            for (k = 0; k < 4; k++) {
                streamed_texture_regs[k][1] = 0xFFA0000000E0UL;
                streamed_texture_regs[k][2] = 0x40000400004000UL;
            }
        }
        moby_class_register_slot(class_data, 0, &D_0021F0C0, class_id);
        D_002469F0[extra_class_count - 1] = 0xFFFC0000;
        fill_words(D_00247160 + extra_class_count * 16, -1, 0x10);
        return;
    }
    moby_class_register_slot(class_data, (u8 *)rows - slot * 16, head, class_id);
}
