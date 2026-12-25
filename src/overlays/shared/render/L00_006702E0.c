/* C adapted from rac3-decomp func_003D9FE8 (NTSC-U func_003D9EA0, commit 403f30a9) */
#include "common.h"
#include "names/level_00.h"
typedef struct { s16 a; s16 b; } T_D46E0;
typedef struct { u8 p0[0x33]; u8 f33; } E_D46E0;
typedef struct { u8 p0[0xF]; u8 cnt; u8 q[0xC]; E_D46E0 *ent; } O_D46E0;
extern s32 D_00331900[];
extern O_D46E0 *tie_classes[];
extern T_D46E0 D_00331300[];
/* For every material of each tie class listed in D_00331900, replaces the low 14 bits of two
   words with the override values for its texture, when nonzero; these are probably texture
   memory addresses. */
void func_L00_006702E0(void) {
    s32 *class_id;
    s32 i;
    O_D46E0 *tie_class;
    u8 *material;
    for (class_id = D_00331900; *class_id >= 0; class_id++) {
        tie_class = tie_classes[*class_id];
        material = (u8 *)tie_class->ent;
        for (i = 0; i < tie_class->cnt; i++) {
            T_D46E0 *override = &D_00331300[material[0x33]];
            if (override->a != 0) { *(u32 *)material = (*(u32 *)material & 0xFFFFC000) | override->a; }
            if (override->b != 0) { *(u32 *)(material + 0x20) = (*(u32 *)(material + 0x20) & 0xFFFFC000) | override->b; }
            material += 0x50;
        }
    }
}

