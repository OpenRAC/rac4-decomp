#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct { s32 *data; s32 packed_count; s32 reserved[2]; } Group;
typedef struct { u8 bytes[12]; u32 offset; } TextureMap;
typedef struct { u64 packed[3]; } Descriptor;

extern s32 vram_layout_pal[];
extern u64 streamed_texture_regs[];
extern u8 moby_class_slot[];
extern vu0_q class_texture_mappings[];
extern void texture_packets_setup(Group *, const u8 *, const u8 *, s32);

/* Relocate references within the resource and apply its texture mapping. */
void moby_class_relocate(u8 *base, const u8 *palette, const u8 *mapping, s32 bank)
{
    u32 *words = (u32 *)base;
    s32 count = base[4] + base[5] + base[6] + base[0xA];
    s32 i;

    if (base[0x2C]) {
        count += ((u8 *)((u32)base + (base[0x2C] << 4)))[1];
    }
    if (words[0]) {
        u32 *group = (u32 *)(words[0] = (u32)base + words[0]);
        for (i = 0; i < count; ++i, group += 4) {
            group[0] += (u32)base;
            group[2] += (u32)base;
        }
    }
    if (words[4])
        words[4] = (u32)base + words[4];
    if (words[5])
        words[5] = (u32)base + words[5];
    if (words[6])
        words[6] = (u32)base + words[6];
    if (words[7]) {
        s32 entries = *(s32 *)(words[7] = (u32)base + words[7]);
        for (i = 0; i < entries; ++i) {
            ((u32 *)words[7])[i + 1] += (u32)base;
        }
    }
    if (words[8]) {
        TextureMap *entry = (TextureMap *)(words[8] = (u32)base + words[8]);
        do {
            u8 *index = entry->bytes;
            entry->offset += (u32)base;
            while (*index != 0xFF) {
                *index = mapping[*index];
                ++index;
            }
            if ((s32)entry->offset < 0)
                break;
            ++entry;
        } while (1);
    }
    if (base[0xB]) {
        s32 rows = base[0xB] >> 4;
        s32 stride = base[0xB] & 15;
        u16 *dst = (u16 *)(words[8] - stride * rows * 1024 - 16);
        s32 j;
        for (j = 0; j < rows; ++j) {
            if (palette) {
                s32 color = *(const s16 *)(palette + mapping[j] * 16 + 0xA);
                dst[j] = color + (vram_layout_pal[11] >> 8);
            } else {
                dst[j] = (((Descriptor *)streamed_texture_regs)[mapping[j]].packed[0] >> 37) & 0x3FFF;
            }
        }
    }
    if (words[0x28 / 4])
        words[0x28 / 4] = (u32)base + words[0x28 / 4];
    {
        s32 k;
        for (k = 0; k < base[0xC]; ++k) {
            u32 *rel = words + 0x48 / 4 + k;
            if (*rel) {
                u8 *entry = (u8 *)(*rel = (u32)base + *rel);
                u32 *fields = (u32 *)entry;
                if (entry[0x13])
                    return;
                if (!base[8] && entry[0x10] >= 2)
                    entry[0x10] = 1;
                if (fields[6]) {
                    u32 *nested = (u32 *)((u32)entry + fields[6]);
                    fields[6] = (u32)nested;
                    if (nested[0])
                        nested[0] = (u32)entry + nested[0];
                    nested = (u32 *)fields[6];
                    if (nested[1])
                        nested[1] = (u32)entry + nested[1];
                }
                if (fields[5])
                    fields[5] = (u32)entry + fields[5];
                if (fields[7])
                    fields[7] = (u32)entry + fields[7];
            }
        }
    }
    if (bank >= 0) {
        class_texture_mappings[moby_class_slot[bank]] = *(const vu0_q *)mapping;
    }
    if (words[0]) {
        texture_packets_setup((Group *)words[0], palette, mapping, count);
    }
    if (base[0x47] == 0xFF)
        base[0x47] = 0;
}
