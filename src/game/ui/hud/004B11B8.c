#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 func_00498D70(void);
extern s32 func_00498D90(void);
extern void func_004B15E8(void);
extern void ranked_scoreboard_update_clock(void);
extern void func_00501730(s32 *group, s32 a, f32 value);
typedef struct Type1 {
    int f0, f4, f8;
    char p[0x2C];
    unsigned char f38;
} Type1;
extern Type1 ranked_scoreboard_state[];
extern s32 D_221728;

/* When the ranked list is ready, rebuilds the layout if the number of rows (at most 4) changed,
   then updates the clock. */
void func_004B11B8(void)
{
    s32 row_count;

    if (func_00498D90() != 0) {
        ranked_scoreboard_state[0].f38 = 1;
        row_count = func_00498D70();
        if (!(row_count < 5))
            row_count = 4;
        if (row_count != ranked_scoreboard_state[0].f4) {
            func_00501730(&D_221728, -1, 0.0f);
            ranked_scoreboard_state[0].f4 = row_count;
            func_004B15E8();
        }
        ranked_scoreboard_update_clock();
    }
}
