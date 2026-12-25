#include "common.h"
#include "names/game_data.h"

typedef struct {
    s32 offs[0x53];
} Row_463D70;

typedef struct {
    u8 pad[0xDAB8];
    s32 hdr;
    s32 base;
    u8 pad2[0x38];
    Row_463D70 rows[1];
} State_463D70;

extern State_463D70 D_001C2040[];
extern s32 level_load_state[];
extern u8 D_001CFAF8[];
extern void func_00163840(s32, s32, s32, s32, void *, s32, s32);

/* Reads file i of the current row from the disc into its buffer, if it is not empty. */
s32 func_00463D70(s32 i) {
    State_463D70 *s = D_001C2040;
    s32 n = level_load_state[0x1C];
    s32 arg = level_load_state[0x2A];
    s32 start = s->rows[n].offs[i];
    s32 size = s->rows[n].offs[i + 1] - start;

    if (size > 0) {
        func_00163840(0, arg, start + s->base, size, D_001CFAF8, 0, 0);
    }
    return 1;
}
