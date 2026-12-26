#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_L00_005C9638(s32 a, s32 b, s32 c, void *d, f32 e, f32 f, f32 g, f32 h);
extern s32 func_L00_005E60A0(s32);
extern s32 func_L00_00702698(s32, s32 *);

typedef union {
    s32 words[23 * 6];
    struct {
        s32 e[3];
        s32 id;
        s32 key;
        s32 pad;
    } rows[23];
} Table;

extern Table wandering_character_line_table;
extern u8 level_progress_short[];
s32 wandering_character_used_lines = 0;
s32 wandering_character_used_lines_second_group = 0;

/* Says a random line of a group (0 or 1) that is unused and whose item, if any, the player owns:
   requests each message of the table row and marks it used. Does nothing while pvars +0x37C is
   set. */
void wandering_character_say_line(u8 *moby, s32 group)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 indices[23];
    s32 out;
    s32 i;
    s32 selected;
    s32 bit;
    s32 *groups;
    s32 *items;
    s32 period;

    if (*(s32 *)(vars + 0x37C))
        return;
    out = 0;
    groups = &wandering_character_line_table.words[4];
    items = groups - 1;
    i = 0;
    period = 20;
    do {
        if (((group != 0 ? wandering_character_used_lines_second_group : wandering_character_used_lines) & (1 << i)) == 0 && groups[i * 6] == group) {
            if (items[i * 6] != 0) {
                s32 n = -1;
                s32 j = func_L00_00702698(items[i * 6], &n);
                s32 m = (n - 1) % period;
                if (level_progress_short[j * 12 + m * 0x304 + 9] == 0)
                    continue;
            }
            indices[out++] = i;
        }
    } while (++i < 23);
    if (out <= 0)
        return;

    selected = func_L00_005E60A0(out);
    for (i = 0; i < 3; i++) {
        if (wandering_character_line_table.rows[indices[selected]].e[i] != -1)
            func_L00_005C9638(*(s16 *)&wandering_character_line_table.rows[indices[selected]].e[i], -1, 3, moby, 0.0f, 2.0f, 0.0f, 32.0f);
    }
    bit = 1 << *(s32 *)(vars + 0x380);
    if (group == 0)
        wandering_character_used_lines |= bit;
    else
        wandering_character_used_lines_second_group |= bit;
    *(s32 *)(vars + 0x380) = indices[selected];
}
