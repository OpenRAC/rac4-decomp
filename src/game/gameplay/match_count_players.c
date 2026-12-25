#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 libc_memset(void *, s32, s32);
extern void *hero_list[];

typedef struct {
    s32 f00[0x2F14 / 4];
    s32 f2F14;
} Entity;

typedef struct {
    s32 f00[0x6C / 4];
    s32 f6C;
    s32 f70;
} Global;

extern Global match_stats;

/* Counts the heroes present and the distinct teams among them, adding both to the match
   counters. */
void match_count_players(void) {
    s64 seen[2];
    void **p;
    void *hero;
    s32 i;

    libc_memset((void *)seen, 0, 0xB);

    for (i = 9, p = hero_list; i >= 0; p++, i--) {
        hero = *p;
        if (hero != 0) {
            match_stats.f6C++;
            if (((Entity *)hero)->f2F14 < 0xB && ((u8 *)seen)[((Entity *)hero)->f2F14] == 0) {
                match_stats.f70++;
                ((u8 *)seen)[((Entity *)hero)->f2F14] = 1;
            }
        }
    }
}
