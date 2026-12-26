#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    u8 pad8[0x14];
} Type1;
typedef struct {
    u8 pad0[4];
    u8 f4;
    u8 f5;
    u8 pad6[0xA];
} Type2;

extern s32 ui_palette_get_color(s32, s32);
extern Type1 map_marks_short[];
extern Type2 map_mark_kinds[];

/* Passes entry arg0's word at +4 (or, when negative, its `map_mark_kinds` record's byte at +4) and that record's byte at +5 to `ui_palette_get_color`. */
s32 map_mark_get_color(s32 arg0) {
    s32 v = map_marks_short[arg0].f4;
    if (v < 0) {
        v = ((Type2 *)((map_marks_short[arg0].f0 << 4) + (s32)map_mark_kinds))->f4;
    }
    return ui_palette_get_color(v, ((Type2 *)((map_marks_short[arg0].f0 << 4) + (s32)map_mark_kinds))->f5);
}
