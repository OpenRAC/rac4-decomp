#include "common.h"

#include "vu0.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad[0x18];
    u8 *entry;
} CollContext;

extern u8 *func_006658C0(s32);
extern s32 func_L00_005A38F8(vu0_q *, vu0_q *, s32, u8 *, s32);
extern void func_L00_006800F8(s32);
extern void func_L00_00680248(void);
extern s32 func_L00_006F3958(void *);
extern void moby_set_state_level(u8 *, s32, s32);

extern CollContext trace_result_short;

static __inline__ s32 func_L01_0050E650_check(CollContext *context) {
    u8 *entry = context->entry;
    s32 valid = 0;

    if (entry != 0 && entry[0x20] != 0xFE && entry[0x20] != 0xFD &&
        (*(s16 *)(entry + 0xBC) == 0x186D || *(s16 *)(entry + 0xBC) == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Traces from the turret to a hero, moving a hit breakable in state 3 to state 4. Returns 0 when
   the trace hits a turret or boss moby (class 0x2689 or 0x2510), and 1 otherwise, also without
   tracing when the hero is down or in certain states. */
s32 station_turret_line_of_fire_clear(u8 *moby, s32 hero_index) {
    vu0_q origin;
    vu0_q target;
    u8 *hero;
    vu0_q *start;
    vu0_q *end;
    s32 hit;
    s32 hero_state;

    origin = *(vu0_q *)(moby + 0x10);
    hero = func_006658C0(hero_index);
    if (*(f32 *)(hero + 0x2E20) <= 0.0f) {
        return 1;
    }
    hero_state = *(s32 *)(hero + 0x25CC);
    if (hero_state == 0x39 || hero_state == 0x68 || hero_state == 0x6A || hero_state == 0x76 || hero_state == 0x7A ||
        hero_state == 0x7B || hero_state == 0x7E || hero_state == 0x7F || hero_state == 0x94 || hero_state == 0x99) {
        return 1;
    }
    if (func_L00_006F3958(hero) != 0) {
        return 1;
    }

    target = *(vu0_q *)(hero + 0xA0);
    start = &origin;
    end = &target;
    func_L00_006800F8(-1);
    hit = func_L00_005A38F8(start, end, 0, moby, 0);
    if (hit) {
        if (func_L01_0050E650_check(&trace_result_short)) {
            u8 *entry = trace_result_short.entry;
            if ((u8)(entry[0x20] ^ 3) == 0) {
                moby_set_state_level(entry, 4, -1);
            }
        }
    }
    func_L00_00680248();
    if (hit && trace_result_short.entry != 0) {
        s16 hit_id = *(s16 *)(trace_result_short.entry + 0xBC);
        if (hit_id == 0x2689 || hit_id == 0x2510) {
            return 0;
        }
    }
    return 1;
}
