/* Not matching yet: SIZE ours 1640 / disc 1648 (tools/try_func.py func_L01_005A1B38 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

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

extern s32 D_0021DDB8;
extern s32 D_0021E894;
extern f32 D_00222B8C;
extern Zone *D_00222C14;
extern s32 D_002239D0[2];
extern Moby *D_00247BC0[];
extern s32 func_00453508(s16 *);
extern Query *func_0047BBD8(Moby *);
extern s32 func_004FE948(s32 *, s32, s32, s32);
extern s32 func_L00_005A00F8(void);
extern void func_L00_005F1430(Moby *);
extern void func_L00_005F1498(Moby *);
extern void func_L00_00710C08(void);
extern void func_L00_00710C10(void);
extern s32 func_L01_0056E6F0(Moby *);
extern void func_L01_005A1370(s32);
extern s32 func_L01_005A1778(Moby *, Query *, Moby *, s32);
extern void func_L01_005A1958(Query *, Moby *, s32, vu0_q, s32);
extern Moby *func_L01_005A2570(Moby *);

/* 1 if the object is in one of the eight slots. */
static __inline__ s32 is_listed(Query *query, Moby *target) {
    s32 found = 0;
    s32 i;

    for (i = 0; i < 8 && !found; i++) {
        found |= query->slots[i] == target;
    }
    return found;
}

/* 1 if it is the object's turn: each has one frame in mask + 1. */
static __inline__ s32 is_turn(Moby *moby, s32 mask) {
    return (D_0021DDB8 & mask) == (((s32)moby >> 8) & mask);
}

#define OO1 entry->moby
#define OO2 D_00247BC0[i]
static __inline__ s32 is_same(s32 zone, s32 id) { return (zone & 0x7F) == (id & 0x7F); }
static __inline__ s32 is_turn2(Moby *moby, s32 mask) {
    return (((s32)moby >> 8) & mask) == (D_0021DDB8 & mask);
}
/* Finds the targets of an object. */
Moby *func_L01_005A1B38(Moby *moby) {
    Query *query = func_0047BBD8(moby);
    s32 zone, mask, free, j;
    vu0_q position;
    Moby *target;

    if (query == 0) {
        return 0;
    }
    if (func_L00_005A00F8()) {
        func_L00_005F1498(moby);
        return 0;
    }
    zone = func_L01_0056E6F0(moby);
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
    func_00453508(&query->any);
    func_00453508(&query->hold);
    if (D_00222B8C > 0.95f) {
        mask = 7;
    }
    free = 0;
    if ((D_0021DDB8 & mask) == (((s32)moby >> 8) & mask)) {
        s32 i;

        for (i = 0; i < 8; i++) {
            if (query->slots[i] == 0) {
                free++;
            } else if (func_L01_005A1778(moby, query, query->slots[i], 0) == 0) {
                if (query->chosen == query->slots[i]) {
                    if (query->mode == 2 && !(query->flags & 1)) {
                        continue;
                    }
                    func_L00_005F1430(moby);
                }
                query->slots[i] = 0;
                query->scores[i] = 0;
                free++;
            }
        }
        if ((D_0021DDB8 & mask) == (((s32)moby >> 8) & mask)
            && ((query->flags & 0x20) || query->mode != 2 || (query->zone & 0x7F) == (((s32)moby >> 8) & 0x7F))) {
            if (query->zone >= 0 && query->any == 0) {
                if (free > 0) {
                    Entry *entry;
                    s32 left;

                    func_L01_005A1370(query->zone);
                    for (entry = D_00222C14[query->zone].entries, left = entry->count; free > 0 && left > 0; left--, entry++) {
                        
                        { s32 found = 0; for (j = 0; j < 8 && !found; j++) { found |= query->slots[j] == OO1; }
 if (!found && func_L01_005A1778(moby, query, OO1, 1)) {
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
                }
            } else {
                f32 range = query->range;

                if (query->any != 0) {
                    query->range = 500.0f;
                }
                if (free > 0 && query->range > 0.0f) {
                    s32 i;

                    for (i = 0; i < D_0021E894 && free > 0; i++) {
                        
                        { s32 found = 0; for (j = 0; j < 8 && !found; j++) { found |= query->slots[j] == OO2; }
 if (!found && func_L01_005A1778(moby, query, OO2, 0)) {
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
        if ((D_0021DDB8 & mask) == (((s32)moby >> 8) & mask)) {
            u8 first = query->next;

            u8 index;

            do {
                query->next = index = func_004FE948(D_002239D0, query->next + 1, 0, 7);
            } while (index != first && query->slots[index] == 0);
            if (query->slots[index] != 0) {
                func_L01_005A1958(query, query->slots[index], index, position, mask);
            }
        }
    } else if ((D_0021DDB8 & 7) == (((s32)moby >> 8) & 7)) {
        func_L01_005A1958(query, query->chosen, query->index, position, 7);
    }
    if (query->flags & 0x400) {
        func_L00_00710C08();
    }
    if (query->mode == 2 && query->hold == 0 && query->scores[query->index] < query->limit && (query->flags & 1)) {
        func_L00_005F1430(moby);
    }
    if ((D_0021DDB8 & mask) == (((s32)moby >> 8) & mask)) {
        target = func_L01_005A2570(moby);
    } else {
        target = query->chosen;
    }
    if (target != 0) {
        query->seen = D_0021DDB8;
    } else if (query->seen > D_0021DDB8) {
        query->seen = 0;
    }
    return target;
}
