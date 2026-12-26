/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad0[0x10];
    Moby *chosen;
    u8 pad14[2];
    s16 mode;
    s16 age;
    s16 pad1A;
    u16 flags;
    s16 hold;
    u8 pad20[8];
    s32 seen;
    s16 any;
    s16 pad2E;
    s32 zone;
    f32 range;
    f32 height;
    u8 next;
    u8 index;
    u8 delay;
    u8 pad3F[5];
    f32 lift;
    f32 pad48;
    f32 limit;
    Moby *slots[8];
    f32 scores[8];
} Query;

typedef struct {
    Moby *moby;
    u8 count;
} Entry;

typedef struct {
    Entry entries[28];
} Zone;

extern s32 game_frame_count;
extern s32 target_moby_count;
extern f32 D_00222B8C;
extern Zone *D_00222C14;
extern s32 D_002239D0[2];
extern Moby *D_00247BC0[];
extern s32 timer_tick_short(s16 *);
extern Query *moby_pvar_header_word0c(Moby *);
extern s32 int_wrap_range(s32 *, s32, s32, s32);
extern s32 func_L00_005A00F8(void);
extern void target_record_clear(Moby *);
extern void moby_target_slots_release(Moby *);
extern void func_L00_00710C08(void);
extern void func_L00_00710C10(void);
extern s32 encounter_member_get_target_zone(Moby *);
extern void enemy_zone_targets_refresh(s32);
extern s32 target_query_accepts(Moby *, Query *, Moby *, s32);
extern void target_update_watch_share(Query *, Moby *, s32, vu0_q, s32);
extern Moby *target_pick_from_list(Moby *);

/* Keeps the list of an object's targets and returns the one it is after, or 0. Each object has its turn in one frame of mask + 1: then
 * targets that are gone are dropped, free slots are filled from the object's zone or from all objects, and one slot is judged again. */
Moby *target_list_update(Moby *moby) {
    Query *query = moby_pvar_header_word0c(moby);
    s32 zone, mask, free, j;
    vu0_q position;
    Moby *target;

    if (query == 0) {
        return 0;
    }
    if (func_L00_005A00F8()) {
        moby_target_slots_release(moby);
        return 0;
    }
    zone = encounter_member_get_target_zone(moby);
    if (query->zone == -1) {
        query->zone = zone;
    } else if (zone != -1) {
        query->zone = zone;
    }
    if (query->delay == 0) {
        query->delay = 20;
    }
    if (query->age < 32000) {
        query->age++;
    }
    mask = 3;
    timer_tick_short(&query->any);
    timer_tick_short(&query->hold);
    if (D_00222B8C > 0.95f) {
        mask = 7;
    }
    free = 0;
    if ((game_frame_count & mask) == (((s32)moby >> 8) & mask)) {
        s32 i;

        for (i = 0; i < 8; i++) {
            if (query->slots[i] == 0) {
                free++;
            } else if (target_query_accepts(moby, query, query->slots[i], 0) == 0) {
                if (query->chosen == query->slots[i]) {
                    if (query->mode == 2 && !(query->flags & 1)) {
                        continue;
                    }
                    target_record_clear(moby);
                }
                query->slots[i] = 0;
                query->scores[i] = 0;
                free++;
            }
        }
        if ((game_frame_count & mask) == (((s32)moby >> 8) & mask)
            && ((query->flags & 0x20) || query->mode != 2 || (game_frame_count & 0x7F) == (((s32)moby >> 8) & 0x7F))) {
            if (query->zone >= 0 && query->any == 0) {
                if (free > 0) {
                    Entry *entry;
                    s32 left;

                    enemy_zone_targets_refresh(query->zone);
                    for (entry = D_00222C14[query->zone].entries, left = entry->count; free > 0 && left > 0; left--, entry++) {
                        s32 found = 0;

                        for (j = 0; j < 8 && !found; j++) {
                            found |= query->slots[j] == entry->moby;
                        }
                        if (!found && target_query_accepts(moby, query, entry->moby, 1)) {
                            for (j = 0; j < 8; j++) {
                                if (query->slots[j] == 0) {
                                    query->slots[j] = entry->moby;
                                    query->scores[j] = 0;
                                    free--;
                                    break;
                                }
                            }
                        }
                    }
                }
            } else {
                f32 range = query->range;

                if (query->any != 0) {
                    query->range = 500.0f;
                }
                if (free > 0 && query->range > 0.0f) {
                    s32 i;

                    for (i = 0; i < target_moby_count && free > 0; i++) {
                        s32 found = 0;

                        for (j = 0; j < 8 && !found; j++) {
                            found |= query->slots[j] == D_00247BC0[i];
                        }
                        if (!found && target_query_accepts(moby, query, D_00247BC0[i], 0)) {
                            for (j = 0; j < 8; j++) {
                                if (query->slots[j] == 0) {
                                    query->slots[j] = D_00247BC0[i];
                                    query->scores[j] = 0;
                                    free--;
                                    break;
                                }
                            }
                        }
                    }
                }
                query->range = range;
            }
        }
    }
    position = moby->position;
    position = vu0_add_z(position, vu0_load_x(query->lift));
    if (query->flags & 0x400) {
        func_L00_00710C10();
    }
    if ((query->flags & 0x40) || query->mode != 2) {
        if ((game_frame_count & mask) == (((s32)moby >> 8) & mask)) {
            u8 first = query->next;
            u8 index;

            do {
                query->next = index = int_wrap_range(D_002239D0, query->next + 1, 0, 7);
            } while (index != first && query->slots[index] == 0);
            if (query->slots[index] != 0) {
                target_update_watch_share(query, query->slots[index], index, position, mask);
            }
        }
    } else if ((game_frame_count & 7) == (((s32)moby >> 8) & 7)) {
        target_update_watch_share(query, query->chosen, query->index, position, 7);
    }
    if (query->flags & 0x400) {
        func_L00_00710C08();
    }
    if (query->mode == 2 && query->hold == 0 && query->scores[query->index] < query->limit && (query->flags & 1)) {
        target_record_clear(moby);
    }
    if ((game_frame_count & mask) == (((s32)moby >> 8) & mask)) {
        target = target_pick_from_list(moby);
    } else {
        target = query->chosen;
    }
    if (target != 0) {
        query->seen = game_frame_count;
    } else if (query->seen > game_frame_count) {
        query->seen = 0;
    }
    return target;
}
