#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { s32 off; s32 sz; } E_3B71B8;
typedef struct { u8 pad0[0xA8]; s32 fA8; s32 fAC; u8 padB0[0x30]; s32 fE0[0x44]; } S_225780_3B71B8;
typedef struct { u8 pad0[8]; s32 f8; u8 pad1[0x60]; s32 tbl[1]; } H_3B71B8;
typedef struct { u8 pad0[0xC]; s32 fC; s32 f10; u8 pad14[0xC]; H_3B71B8 *f20; } S_227600_3B71B8;
extern S_225780_3B71B8 level_load_state;
extern S_227600_3B71B8 D_0023AB00;
extern s32 D_00221E28;
extern void fill_words();

/* Clears the scene state, sets its two buffer pointers and fills its table of up to 0x44 data
   pointers from entry a of the loaded pack. From rac3-decomp's func_003BC698. */
void func_004F3468(s32 scene_index) {
    H_3B71B8 *header;
    u8 *entry;
    E_3B71B8 *p;
    s32 i;
    s32 data_base;
    s32 heap_offset;
    S_227600_3B71B8 *s;
    fill_words(&level_load_state, 0, 0x230);
    heap_offset = D_00221E28;
    s = &D_0023AB00;
    level_load_state.fAC = s->fC + heap_offset;
    level_load_state.fA8 = s->f10 + heap_offset;
    header = s->f20;
    entry = (u8 *)header + header->f8 + header->tbl[scene_index];
    data_base = (s32)entry + 0x800;
    p = (E_3B71B8 *)entry;
    for (i = 0; i < 0x44 && p->sz != 0; i++, p++) {
        level_load_state.fE0[i] = data_base + p->off;
    }
}
