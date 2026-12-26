/* C adapted from rac3-decomp func_003D9FE8 (NTSC-U func_003D9EA0, commit 403f30a9) */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct { s16 a; s16 b; } TieTextureOverride;
typedef struct { u8 p0[0x33]; u8 texture_index; } TieMaterial;
typedef struct { u8 p0[0xF]; u8 cnt; u8 q[0xC]; TieMaterial *ent; } TieClass;
extern s32 tie_override_class_ids[];
extern TieClass *tie_classes[];
extern TieTextureOverride tie_texture_overrides[];
/* For every material of each tie class listed in `tie_override_class_ids`, replaces the low 14 bits of two
   words with the override values for its texture, when nonzero; these are probably texture
   memory addresses. */
void tie_apply_texture_overrides_level(void) {
    s32 *class_id;
    s32 i;
    TieClass *tie_class;
    u8 *material;
    for (class_id = tie_override_class_ids; *class_id >= 0; class_id++) {
        tie_class = tie_classes[*class_id];
        material = (u8 *)tie_class->ent;
        for (i = 0; i < tie_class->cnt; i++) {
            TieTextureOverride *override = &tie_texture_overrides[material[0x33]];
            if (override->a != 0) { *(u32 *)material = (*(u32 *)material & 0xFFFFC000) | override->a; }
            if (override->b != 0) { *(u32 *)(material + 0x20) = (*(u32 *)(material + 0x20) & 0xFFFFC000) | override->b; }
            material += 0x50;
        }
    }
}

