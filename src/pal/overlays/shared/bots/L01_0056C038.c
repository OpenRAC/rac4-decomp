#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef unsigned int Quadword __attribute__((mode(TI)));

typedef struct Condition {
    s32 area;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14[4];
    f32 f24[4];
    s16 member_limit;
    s16 f36;
    s32 f38;
    u8 f3C[4];
    u8 f40;
    u8 f41;
    u8 f42;
    u8 f43;
    u8 f44;
    s32 f48;
    f32 f4C;
} Condition;

extern s32 area_contains_point(Quadword position, s32 index);
extern s32 func_L01_0056D850(s32 arg0);
extern s32 func_L01_0056D9B0(s32 arg0);
extern void func_L01_0056DFC0(s32 idx, s32 *above, s32 *below, s32 *total, f32 thresh);
extern s32 func_00472818(void *p);
extern f32 func_L01_005A9CA0(void *object);
extern f32 func_L01_00570B30(void *object);
extern s32 moby_list_count(void *arg0);

extern u8 *moby_array;
extern u8 *D_00222CF4;
extern s32 D_00222E60;
extern u16 *moby_group_lists[];
extern u8 *hero_pointers[10];

/* Returns 1 when every condition that is set holds, else 0: a moby inside an area or a squad or
   area state, a hero matching a key, the dead count of a group, moby states and levels, and,
   when a member list is given, how many it holds. */
s32 func_L01_0056C038(Condition *condition, void *member_list)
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
        if (condition->f4 != -1) {
            if (area_contains_point(*(Quadword *)&moby_array[condition->f4 * 256 + 0x10], condition->area) != (condition->f40 & 1))
                return 0;
        } else {
            if (condition->f40 == 0 && func_L01_0056D850(condition->area) != 0)
                return 0;
            if (condition->f40 == 1 && func_L01_0056D9B0(condition->area) == 0)
                return 0;
            if (condition->f40 == 2 && func_L01_0056D9B0(condition->area) != 0)
                return 0;
            if (condition->f40 == 3 && func_L01_0056D850(condition->area) == 0)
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
    if (condition->f8 != -1) {
        if (condition->f36 == -2) {
            func_L01_0056DFC0(condition->f8, &above, &below, &total, 1.0f);
            r = below != 0;
            if (condition->f44 == 0)
                r ^= 1;
            if (r)
                return 0;
        }
        if (condition->f36 == -1) {
            func_L01_0056DFC0(condition->f8, &above, &below, &total, 0.02f);
            r = above == 0;
            if (condition->f44 == 0)
                r ^= 1;
            if (r)
                return 0;
        }
        if (condition->f36 >= 0) {
            func_L01_0056DFC0(condition->f8, &above, &below, &total, 1.0f);
            r = above < condition->f36;
            if (condition->f44 == 0)
                r ^= 1;
            if (r)
                return 0;
        }
    }
    if (condition->fC != -1) {
        s32 state = func_00472818(&moby_array[condition->fC * 256]);

        if (condition->f41 != state)
            return 0;
    }
    if (condition->f48 >= 0) {
        f32 value = func_L01_005A9CA0(&moby_array[condition->f48 * 256]);
        if (value < condition->f4C)
            return 0;
        if (value >= 1.0f)
            condition->f48 = -2;
    }
    if (condition->f10 != -1) {
        list = moby_group_lists[condition->f10];
        found = 0;
        while ((condition->f10 & 0xFF) != 0xFF && condition->f10 <= D_00222E60 && list != NULL
               && ((s16)list[-1] >= 0 || list == moby_group_lists[condition->f10])) {
            object = &moby_array[(*list & 0x7FFF) * 256];
            if (object == NULL)
                break;
            if (func_00472818(object) == 0) {
                found = 1;
                break;
            }
            list++;
        }
        if (condition->f42 == found)
            return 0;
    }
    for (i = 0; i < 4; i++) {
        if (condition->f14[i] != -1) {
            f32 level = func_L01_00570B30(&moby_array[condition->f14[i] * 256]);

            if (condition->f3C[i] != 0 ? level < condition->f24[i] : condition->f24[i] <= level)
                return 0;
        }
    }
    if (condition->member_limit == 0xFF)
        return 1;
    if (member_list == NULL)
        return 1;
    if (condition->f43 == 0 && condition->member_limit < moby_list_count(member_list))
        return 0;
    if (condition->f43 != 0 && moby_list_count(member_list) <= condition->member_limit)
        return 0;
    return 1;
}
