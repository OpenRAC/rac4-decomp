/* Adapted from the exact PAL src/pal/game/system/particle_textures_init.c, with the NTSC-U sprite and copy bindings. */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct SpritePack {
    s32 count;
    s32 pad4;
    s32 data_offset;
    s32 data_size;
    s32 offsets[1];
} SpritePack;

typedef struct SpriteCoord {
    s32 u;
    s32 v;
} SpriteCoord;

extern u8 particle_texture_data[];
extern u8 *particle_texture_lists[];
extern SpriteCoord particle_texture_coords[];
extern s32 particle_texture_init_index;
extern void copy_aligned(void *, const void *, s32);

/* Rebases the sprite offsets of pack onto `particle_texture_data`, copies its data there, then fills n (u, v) pairs
 * from src: u = ((base + x) << 4) + y, v = ((base + z) << 4) + floor(log2(w)). */
void particle_textures_init(SpritePack *pack, s32 base, s32 *src, s32 n)
{
    s32 *offs = pack->offsets;
    s32 count = pack->count;
    s32 data = pack->data_offset;
    s32 size = pack->data_size;
    s32 i;

    for (i = 0; i < count; i++, offs++) {
        if (*offs == 0) {
            particle_texture_lists[i] = particle_texture_data;
        } else {
            particle_texture_lists[i] = (u8 *)(*offs - (data - (s32)particle_texture_data));
        }
    }
    copy_aligned(particle_texture_data, (u8 *)pack + data, size);
    for (particle_texture_init_index = 0; particle_texture_init_index < n; particle_texture_init_index++) {
        s32 x = *src++;
        s32 y = *src++;
        s32 z = *src++;
        s32 w = *src++;

        particle_texture_coords[particle_texture_init_index].u = ((base + x) << 4) + y;
        {
            s32 lw = 30 - plzcw_asm(w);
            particle_texture_coords[particle_texture_init_index].v = ((base + z) << 4) + lw;
        }
    }
}
