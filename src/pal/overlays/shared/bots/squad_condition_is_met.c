#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef unsigned int Quadword __attribute__((mode(TI)));

typedef struct Condition {
    s32 area;
    s32 area_moby_index;
    s32 group;
    s32 dead_check_moby_index;
    s32 alive_group;
    s32 level_moby_indexes[4];
    f32 level_thresholds[4];
    s16 member_limit;
    s16 dead_count_limit;
    s32 f38;
    u8 is_level_below[4];
    u8 area_test_mode;
    u8 expected_dead;
    u8 expect_group_dead;
    u8 is_count_minimum;
    u8 is_count_test_inverted;
    s32 task_moby_index;
    f32 min_task_progress;
} Condition;

extern s32 area_contains_point(Quadword position, s32 index);
extern s32 volume_contains_all_players(s32 arg0);
extern s32 volume_contains_any_player(s32 arg0);
extern void moby_group_count_by_switch_value(s32 idx, s32 *above, s32 *below, s32 *total, f32 thresh);
extern s32 moby_is_dead_or_excluded(void *p);
extern f32 squad_get_task_progress(void *object);
extern f32 moby_get_switch_value(void *object);
extern s32 moby_list_count(void *arg0);

extern u8 *moby_array;
extern u8 *D_00222CF4;
extern s32 moby_group_last_index;
extern u16 *moby_group_lists[];
extern u8 *hero_pointers[10];

/* Returns 1 when every condition that is set holds, else 0: a moby inside an area or a squad or
   area state, a hero matching a key, the dead count of a group, moby states and levels, and,
   when a member list is given, how many it holds. */
s32 squad_condition_is_met(Condition *condition, void *member_list)
{
    s32 above;
    s32 below;
    s32 total;
    u8 r;
    s32 found;
    s32 i;
    u16 *list;
    u8 *object;

    if (condition == NULL)
        return 0;
    if (condition->area != -1) {
        if (condition->area_moby_index != -1) {
            if (area_contains_point(*(Quadword *)&moby_array[condition->area_moby_index * 256 + 0x10], condition->area) != (condition->area_test_mode & 1))
                return 0;
        } else {
            if (condition->area_test_mode == 0 && volume_contains_all_players(condition->area) != 0)
                return 0;
            if (condition->area_test_mode == 1 && volume_contains_any_player(condition->area) == 0)
                return 0;
            if (condition->area_test_mode == 2 && volume_contains_any_player(condition->area) != 0)
                return 0;
            if (condition->area_test_mode == 3 && volume_contains_all_players(condition->area) == 0)
                return 0;
        }
    }
    if (condition->f38 != -1) {
        u8 *p;
        s32 j;
        s32 hit = 0;
        s32 key = *(s32 *)&D_00222CF4[condition->f38 * 32 + 0x10];

        for (j = 0, p = hero_pointers[0]; j < 10; p = hero_pointers[++j]) {
            if (p != NULL && *(s32 *)(p + 0x4A0) == key)
                hit = 1;
        }
        if (!hit)
            return 0;
    }
    if (condition->group != -1) {
        if (condition->dead_count_limit == -2) {
            moby_group_count_by_switch_value(condition->group, &above, &below, &total, 1.0f);
            r = below != 0;
            if (condition->is_count_test_inverted == 0)
                r ^= 1;
            if (r)
                return 0;
        }
        if (condition->dead_count_limit == -1) {
            moby_group_count_by_switch_value(condition->group, &above, &below, &total, 0.02f);
            r = above == 0;
            if (condition->is_count_test_inverted == 0)
                r ^= 1;
            if (r)
                return 0;
        }
        if (condition->dead_count_limit >= 0) {
            moby_group_count_by_switch_value(condition->group, &above, &below, &total, 1.0f);
            r = above < condition->dead_count_limit;
            if (condition->is_count_test_inverted == 0)
                r ^= 1;
            if (r)
                return 0;
        }
    }
    if (condition->dead_check_moby_index != -1) {
        s32 state = moby_is_dead_or_excluded(&moby_array[condition->dead_check_moby_index * 256]);

        if (condition->expected_dead != state)
            return 0;
    }
    if (condition->task_moby_index >= 0) {
        f32 value = squad_get_task_progress(&moby_array[condition->task_moby_index * 256]);
        if (value < condition->min_task_progress)
            return 0;
        if (value >= 1.0f)
            condition->task_moby_index = -2;
    }
    if (condition->alive_group != -1) {
        list = moby_group_lists[condition->alive_group];
        found = 0;
        while ((condition->alive_group & 0xFF) != 0xFF && condition->alive_group <= moby_group_last_index && list != NULL
               && ((s16)list[-1] >= 0 || list == moby_group_lists[condition->alive_group])) {
            object = &moby_array[(*list & 0x7FFF) * 256];
            if (object == NULL)
                break;
            if (moby_is_dead_or_excluded(object) == 0) {
                found = 1;
                break;
            }
            list++;
        }
        if (condition->expect_group_dead == found)
            return 0;
    }
    for (i = 0; i < 4; i++) {
        if (condition->level_moby_indexes[i] != -1) {
            f32 level = moby_get_switch_value(&moby_array[condition->level_moby_indexes[i] * 256]);

            if (condition->is_level_below[i] != 0 ? level < condition->level_thresholds[i] : condition->level_thresholds[i] <= level)
                return 0;
        }
    }
    if (condition->member_limit == 0xFF)
        return 1;
    if (member_list == NULL)
        return 1;
    if (condition->is_count_minimum == 0 && condition->member_limit < moby_list_count(member_list))
        return 0;
    if (condition->is_count_minimum != 0 && moby_list_count(member_list) <= condition->member_limit)
        return 0;
    return 1;
}
