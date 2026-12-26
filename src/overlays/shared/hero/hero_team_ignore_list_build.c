#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

/* Collects the value of each matching table entry into `hero_team_ignore_list`, adds the argument's own values, terminates the list with zero words, and returns the table. */
extern s32 hero_pointers_short[];
extern s32 hero_team_ignore_list[];

s32 *hero_team_ignore_list_build(u8 *hero) {
    s32 i;
    s32 count = 0;
    s32 team = *(s32 *)(hero + 0x2F14);
    u8 *other;

    for (i = 0; i < 10; i++) {
        other = (u8 *)hero_pointers_short[i];
        if (other != NULL && *(s32 *)(other + 0x2F14) == team) {
            u8 *vehicle = *(u8 **)(other + 0x2EF4);
            if (vehicle != NULL) {
                hero_team_ignore_list[count++] = *(s32 *)(vehicle + 0x2B0);
            } else {
                hero_team_ignore_list[count++] = *(s32 *)(other + 0x2EF0);
            }
        }
    }
    hero_team_ignore_list[count] = *(s32 *)(hero + 0x2EF0);
    count++;
    hero = *(u8 **)(hero + 0x2EF4);
    if (hero != NULL) {
        hero_team_ignore_list[count] = *(s32 *)(hero + 0x2B0);
        count++;
        hero_team_ignore_list[count] = 0;
    } else {
        hero_team_ignore_list[count] = 0;
    }
    return hero_team_ignore_list;
}
