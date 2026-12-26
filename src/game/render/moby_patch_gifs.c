/* cflags: -G0 */
/* C adapted from rac3-decomp func_003C3568 (NTSC-U func_003C3450, commit 403f30a9) */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { s16 a; s16 b; } TexturePagePair;
typedef struct { u8 texture_indices[0xC]; s32 gif_data; } GifPatchList;
typedef struct { u8 p0[0x20]; GifPatchList *patch_lists; } ClassPatchData;
extern s32 moby_texture_patch_classes[];
extern ClassPatchData *extra_class_data[];
extern TexturePagePair moby_texture_page_table[];
/* Writes texture page values into the low 14 bits of GIF registers of the mobys of each listed
   class, from a lookup table. */
void moby_patch_gifs(void) {
    s32 *p;
    GifPatchList *e;
    u8 *c;
    u8 *o;
    TexturePagePair *t;
    for (p = moby_texture_patch_classes; *p >= 0; p++) {
        e = extra_class_data[*p]->patch_lists;
        for (;;) {
            o = (u8 *)(e->gif_data & 0x7FFFFFFF);
            c = e->texture_indices;
            if (*c != 0xFF) {
                do {
                    t = &moby_texture_page_table[*c];
                    if (t->a != 0) { *(u32 *)(o + 0x30) = (*(u32 *)(o + 0x30) & 0xFFFFC000) | t->a; }
                    if (t->b != 0) { *(u32 *)(o + 0x40) = (*(u32 *)(o + 0x40) & 0xFFFFC000) | t->b; }
                    c++;
                    o += 0x40;
                } while (*c != 0xFF);
            }
            if (e->gif_data < 0) break;
            e++;
        }
    }
}
