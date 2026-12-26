/* cflags: @divpad -mvu0-use-vf0-vf5 */

#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad[0x18];
    u8 *entry;
} CollContext;

typedef struct {
    u8 pad0[0x18];
    u8 f18;
    u8 f19;
    u16 source_class;
    u8 pad1C[0x14];
} DamageRecord;

extern void moby_damage_sphere(void *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern void damage_record_init(void *, void *, s32, f32, vu0_q);
extern void moby_set_state(void *, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, void *);
extern void player_mobys_restore_collision_except(s32);
extern void player_mobys_clear_collision(void);
extern s32 coll_test_sphere(vu0_q *, s32, s32, void *, f32);
extern void callback_list_append(void *, void (*)(void), void *);
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_delete(void *);
extern void streak_shot_draw_layers(void);

extern u8 draw_callbacks[4];
extern s32 D_00222B50[2];
extern CollContext trace_result;

/* Whether what was hit is alive and of one of two kinds. */
static __inline__ s32 is_target(CollContext *context) {
    u8 *entry = context->entry;
    s32 valid = 0;

    if (entry != 0 && entry[0x20] != 0xFE && entry[0x20] != 0xFD &&
        (*(s16 *)(entry + 0xBC) == 0x186D || *(s16 *)(entry + 0xBC) == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Looks for something between two points. */
static __inline__ s32 sweep(vu0_q *from, vu0_q *to, s32 owner, DamageRecord *damage) {
    player_mobys_restore_collision_except(-1);
    return coll_test_line(from, to, 0, owner, damage);
}

/* Update of a thrown shot: moves it by its velocity, hands damage to whatever it hits and bursts after 240 frames. */
void thrown_shot_update(u8 *object) {
    DamageRecord damage;
    vu0_q next;
    u8 *data = *(u8 **)(object + 0xAC);
    s32 hit;
    s32 age = *(s32 *)(data + 0x24) + 1;

    *(s32 *)(data + 0x24) = age;
    if (age >= 241) {
        moby_damage_sphere(object, *(vu0_q *)(object + 0x10), 0x801, 0, 0.6f, *(f32 *)(data + 0x14), 0.0f, 1, 0);
        moby_set_state(object, 1, -1);
    }
    switch (object[0x20]) {
    case 0:
        next = vu0_add_xyz(*(vu0_q *)(object + 0x10), *(vu0_q *)data);
        damage_record_init(&damage, object, 1, *(f32 *)(data + 0x14), *(vu0_q *)data);
        damage.source_class = *(u16 *)(object + 0xBC);
        hit = sweep((vu0_q *)(object + 0x10), &next, *(s32 *)(object + 0xB8), &damage);
        if (hit) {
            if (is_target(&trace_result)) {
                u8 *entry = trace_result.entry;

                if ((u8)(entry[0x20] ^ 3) == 0)
                    moby_set_state(entry, 4, -1);
            }
        }
        player_mobys_clear_collision();
        if (hit) {
            if (trace_result.entry != 0) {
                if (trace_result.entry != *(u8 **)(data + 0x10)) {
                    vu0_q saved[2];
                    DamageRecord struck;
                    vu0_q push = vu0_resize_copy_in(*(vu0_q *)data, 6.0f, saved);

                    damage_record_init(&struck, object, 0x801, *(f32 *)(data + 0x14), push);
                    struck.f19 = 1;
                    struck.source_class = *(u16 *)(object + 0xBC);
                    struck.f18 = 0;
                    coll_test_sphere((vu0_q *)(object + 0x10), 0, *(s32 *)(object + 0xB8), &struck, 0.6f);
                    moby_set_state(object, 1, -1);
                    return;
                }
            } else {
                vu0_q push = vu0_resize_copy(*(vu0_q *)data, 6.0f);
                DamageRecord struck;

                damage_record_init(&struck, object, 0x801, *(f32 *)(data + 0x14), push);
                struck.f19 = 1;
                struck.source_class = *(u16 *)(object + 0xBC);
                struck.f18 = 0;
                coll_test_sphere((vu0_q *)(object + 0x10), 0, *(s32 *)(object + 0xB8), &struck, 0.6f);
                moby_set_state(object, 1, -1);
                return;
            }
        }
        *(vu0_q *)(object + 0x10) = next;
        break;
    case 1:
        explosion_spawn(*(vu0_q *)(object + 0x10), 0, 3, 3, 3, 3, 3, 0, 0.75f, 0.0f, 0.0f, 2.0f,
            0, 0, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7,
            0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_00222B50);
        moby_delete(object);
        return;
    }
    callback_list_append(draw_callbacks, streak_shot_draw_layers, object);
}
