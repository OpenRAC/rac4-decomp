#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s16 id;
    u8 pad2[0x12];
    s32 unk14;
    s32 timer;
} Slot;

typedef struct {
    u8 pad0[0x14C];
    s32 flags;
    u8 pad150[0x20];
} Player;

typedef struct {
    u8 pad0[8];
    f32 time;
    s32 timer;
} State;

extern s32 D_0021DE3C;
extern s32 *hero_count_ptr;
extern Slot map_marks[64];
extern State D_00308C60;
extern Player map_views[];

extern s32 timer_tick_short(s32 *);
extern s32 func_00453CE8(s32 *);

// Once per frame (when D_0021DE3C is 0): frees every one of the 64 slots of `map_marks` whose
// timer runs out (id -1), and when the timer of D_00308C60 runs out sets it back to 30 and sets
// bit 0x20 in the flags of each player of `map_views`. Then adds 1/50 s to the clock at +8.
void func_004AAA48(void) {
    s32 i;

    if (D_0021DE3C == 0) {
        for (i = 0; i < 64; i++) {
            if (map_marks[i].id != -1 && timer_tick_short(&map_marks[i].timer) != 0) {
                map_marks[i].id = -1;
                map_marks[i].unk14 = 0;
            }
        }
        if (func_00453CE8(&D_00308C60.timer) != 0) {
            D_00308C60.timer = 30;
            for (i = 0; i < *hero_count_ptr; i++) {
                map_views[i].flags |= 0x20;
            }
        }
    }
    D_00308C60.time += 0.020000001f;
}
