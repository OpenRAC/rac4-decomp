#include "common.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"
typedef struct {
    u8 pad[0x26];
    u8 a[10], b[10], c[10];
} Slots;
typedef struct {
    u8 pad[0xAC];
    Slots *slots;
} Object;
extern u8 *match_rules_l41;
/* Returns a factor for the duration of player slot i's active upgrade: the match table entry of
   that item divided by the base entry, or 1 when there is none. */
f32 team_upgrade_get_duration_scale(Object *moby, s32 team) {
    Slots *vars = moby->slots;
    f32 scale = 1.0f;
    s32 table_index;
    s32 v;
    u8 *p;
    if ((u32)team < 10) {
        table_index = -1;
        if (vars->a[team]) {
            v = vars->a[team];
            if (v)
                table_index = v;
        }
        if (vars->b[team]) {
            v = vars->b[team];
            if (v)
                table_index = v + 2;
        }
        if (vars->c[team]) {
            v = vars->c[team];
            if (v)
                table_index = v + 6;
        }
        p = match_rules_l41;
        if (table_index != -1 && p[0x4B])
            scale = (f32)(p + table_index)[0x4B] / (f32)p[0x4B];
    }
    return scale;
}
