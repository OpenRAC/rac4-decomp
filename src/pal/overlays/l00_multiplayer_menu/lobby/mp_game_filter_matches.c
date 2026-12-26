#include "common.h"
#include "pal/menu_options.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 enabled;
    s32 op;
    s32 value;
} MenuFilterRule;

typedef struct {
    u8 pad00[0x118];
    MenuFilterRule rules[70];
} MenuFilter;

s32 mp_game_filter_matches(MenuFilter *filter, const MenuOptionMixedValues *values)
{
    s32 i;
    s32 ok = 1;
    u32 word;
    s32 limit;
    s32 current;

    for (i = 0; i < 70 && ok; i++) {
        MenuFilterRule *rule = &filter->rules[i];
        const MenuOption *option = &mp_game_setting_table_l00[i];

        if (rule->enabled && !*(const u8 *)&option->f0C) {
            mp_game_settings_insert_bits(i, &word, rule->value);
            limit = mp_game_settings_extract_bits(i, word);
            current = mp_game_setting_read_from_list_entry(i, values);
            switch (rule->op) {
            case 0:
                ok = current < limit;
                break;
            case 1:
                ok = current <= limit;
                break;
            case 2:
                ok = current == limit;
                break;
            case 3:
                ok = current >= limit;
                break;
            case 4:
                ok = current > limit;
                break;
            case 5:
                ok = current != limit;
                break;
            }
        }
    }
    return ok;
}
