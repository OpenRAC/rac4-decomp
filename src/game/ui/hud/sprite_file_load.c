#include "common.h"
/* v2 E47 sprite loader from upstream near draft at 3181de05, using the existing integer helper. */
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct SpriteRec {
    u64 f0;
    s16 h;
    s16 w;
    s16 log_a;
    s16 log_b;
} SpriteRec;

typedef struct SpriteItem {
    void *data;
    u8 pad4[0x1C];
} SpriteItem;

typedef struct SpriteGroup {
    s16 count;
    u8 pad2[2];
    s16 f4;
    s16 f6;
    u8 pad8[0x18];
    SpriteItem items[1];
} SpriteGroup;

typedef struct SpriteFile {
    u8 pad0[4];
    s16 loaded;
    s16 group_count;
    u8 pad8[4];
    s16 sprite_count;
    u8 padE[2];
    SpriteRec *sprites;
    void *f14;
    void *f18;
    void *f1C;
    SpriteGroup *groups[1];
} SpriteFile;

typedef struct SpriteState {
    SpriteFile *file;
} SpriteState;

extern SpriteState sprite_state;
extern s32 current_level;

/* Installs a loaded sprite file: turns its offsets into pointers, converts each sprite record to
   width, height and log2 sizes, and relocates the sprite groups' data pointers. Some values of
   `current_level` also override two fields of every group after the first. */
void sprite_file_load(SpriteFile *file) {
    s32 *src;
    s32 i;
    s32 j;
    s32 k;
    s32 m;

    sprite_state.file = file;
    file->loaded = 1;
    sprite_state.file->sprites = (SpriteRec *)((u8 *)sprite_state.file->sprites + (s32)file);
    sprite_state.file->f14 = (u8 *)sprite_state.file->f14 + (s32)file;
    sprite_state.file->f18 = (u8 *)sprite_state.file->f18 + (s32)file;
    if (sprite_state.file->f1C != NULL) {
        sprite_state.file->f1C = (u8 *)sprite_state.file->f1C + (s32)file;
    }
    src = (s32 *)sprite_state.file->sprites;
    for (i = 0; i < sprite_state.file->sprite_count; i++) {
        s32 w = *src++ >> 4;
        s32 h = *src++ >> 4;
        s32 a = 30 - plzcw_asm(*src++);
        s32 b = 30 - plzcw_asm(*src++);

        sprite_state.file->sprites[i].w = w;
        sprite_state.file->sprites[i].h = h;
        sprite_state.file->sprites[i].log_a = a;
        sprite_state.file->sprites[i].log_b = b;
        sprite_state.file->sprites[i].f0 = 0;
    }
    for (k = 0; k < sprite_state.file->group_count; k++) {
        SpriteGroup *g;

        g = sprite_state.file->groups[k] = (SpriteGroup *)((u8 *)sprite_state.file->groups[k] + (s32)file);
        for (j = 0; j < g->count; j++) {
            ((SpriteItem *)g)[j + 1].data = (u8 *)((SpriteItem *)g)[j + 1].data + (s32)file;
        }
    }
    if (current_level > 0 && current_level < 80 && current_level % 20 == 7) {
        for (m = 1; m < sprite_state.file->group_count; m++) {
            sprite_state.file->groups[m]->f4 = 0x2AAA;
            sprite_state.file->groups[m]->f6 = 0x1D4C;
        }
    }
}
