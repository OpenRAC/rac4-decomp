#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct { u8 pad[0x74]; u8 required_difficulty; u8 pad75[0x24]; u8 check_requested; } Inner;
typedef struct { u8 pad[0xAC]; Inner *vars; } Root;
typedef struct { u8 pad[0x14]; s32 value; } Object;

extern s32 current_level;
extern u8 level_progress[];
s32 func_L00_00702608(s32, s32);
Object *func_006C1008(s32);

/* Returns 1 when every entry of type 0 among the level's first 64 has been completed at the pvar
   difficulty or higher (value 5 passes at once). Acts only once per request: returns 0 when the
   pvar request byte is clear. */
s32 objective_all_missions_cleared(Root *moby) {
    s32 i;
    Inner *vars = moby->vars;
    Object *mission;

    if (vars->check_requested == 0) return 0;
    vars->check_requested = 0;
    if (vars->required_difficulty == 5) return 1;
    i = 0;
    do {
        mission = func_006C1008(func_L00_00702608(current_level, i));
        if (mission->value == 0) {
            s32 row = (current_level - 1) % 20;
            if ((s32)level_progress[row * 0x304 + i * 0xC + 0xA] - 1 < vars->required_difficulty) return 0;
        }
        i++;
    } while (i < 0x40);
    return 1;
}
