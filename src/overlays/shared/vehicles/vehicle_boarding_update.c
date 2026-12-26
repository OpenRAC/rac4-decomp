/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x46];
    u8 kind;
    u8 pad68[0x44];
    u8 *vars;
    u8 padB0[0xC];
    s16 oClass;
} Moby;

typedef struct {
    u8 pad0[0x40];
    s32 enterMessage;
    s32 otherMessage;
} VehicleInfo;

typedef struct {
    u8 pad0[0x2B0];
    Moby *moby;
    u8 pad2B4[0x24];
    u32 flags;
    u8 pad2DC[0x48];
    VehicleInfo *info;
    u8 pad328[0x8];
    s32 busy;
    u8 pad334[0xC];
} Vehicle;

typedef struct {
    u8 pad0[0x1A0];
    u64 buttons;
} Pad;

typedef struct {
    u8 *id;
    u8 pad4[0x9C];
    vu0_q position;
    u8 padB0[0x3BA - 0xB0];
    s16 disabled;
    u8 pad3BC[0x2EF8 - 0x3BC];
    Vehicle *vehicle;
    s32 pad2EFC;
    Pad *pad;
    u8 pad2F04[0xC];
    s32 index;
    u8 pad2F14[0x4];
    s32 mounted;
    s32 pad2F1C;
    u8 pad2F20[0x31F0 - 0x2F20];
} Hero;

typedef struct {
    s32 type;
    u8 pad4[0x18];
} Entry;

typedef struct {
    u8 pad0[0x254];
    s32 sound;
} Settings;

extern s32 *hero_count_ptr;
s32 vehicle_count = 0;
extern Hero hero_list[];
extern Vehicle vehicle_list[];
extern Entry D_004C8A98[];
extern Settings online_session_state;
extern s32 vehicle_hero_can_drive(Vehicle *, Hero *);
extern s32 vehicle_hero_can_ride_passenger(Vehicle *, Hero *);
extern void vehicle_event_send(Vehicle *, u8 *, s32, s32);
extern void prompt_claim(s32, s32, s32);

/* Returns the difference of two vectors. */
static __inline__ vu0_q sub_at(const vu0_q *a, const vu0_q *b) { return vu0_sub_xyz(*a, *b); }
/* Returns the squared distance between two points. */
static __inline__ f32 distance_sq(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    saved[0] = vu0_reduce_xyz(vu0_square(sub_at(&a, &b)), vu0_ones());
    return vu0_read_x(saved[0]);
}

/* Returns the vehicle record at an index. */
static __inline__ Vehicle *vehicle_at(s32 index) {
    return &vehicle_list[index];
}

/* Shows a vehicle's prompt to a hero; a class 0x2038 vehicle with a zero variable at +0x2F4 gets
   message 0x230D instead. */
static __inline__ void show(Hero *hero, Vehicle *vehicle, s32 message) {
    Moby *moby = vehicle->moby;

    if (moby->oClass == 0x2038 && *(s32 *)(moby->vars + 0x2F4) == 0) {
        prompt_claim(hero->index, 7, 0x230D);
    } else {
        prompt_claim(hero->index, 7, message);
    }
}

/* Finds the nearest vehicle each idle hero can use and shows its prompt, or boards it when the button is pressed. */
void vehicle_boarding_update(u8 *boarded) {
    s32 i;
    Hero *hero = hero_list;
    Vehicle *v;

    for (i = 0; i < *hero_count_ptr; i++, hero = &hero_list[i]) {

        if (hero->mounted == 0) {
            s32 type = D_004C8A98[hero->index].type;

            if (type == 0 || type == 7) {
                s32 found = -1;
                f32 best = 9999.0f;
                s32 canDrive;
                s32 j;

                for (j = 0; j < vehicle_count; j++) {
                    Moby *m;
                    f32 d;

                    v = vehicle_at(j);
                    if (v == 0) {
                        continue;
                    }
                    m = v->moby;
                    if (m == 0 || m->state == 0xFE || m->state == 0xFD || (u32)(m->kind - 7) < 5 || v->busy != 0) {
                        continue;
                    }
                    if (vehicle_hero_can_drive(v, hero)) {
                        d = distance_sq(hero->position, v->moby->position);
                        if (d < best) {
                            best = d;
                            canDrive = 1;
                            found = j;
                        }
                    } else if (vehicle_hero_can_ride_passenger(v, hero)) {
                        d = distance_sq(hero->position, v->moby->position);
                        if (d < best) {
                            best = d;
                            canDrive = 0;
                            found = j;
                        }
                    }
                }
                if (found >= 0) {
                    VehicleInfo *info;

                    v = &vehicle_list[found];
                    info = v->info;

                    if (*boarded == 0 && hero->disabled == 0
                        && (hero->pad->buttons & 0x1000000002ULL) == 0x1000000000ULL) {
                        *boarded = 1;
                        hero->pad2F1C = 0;
                        hero->vehicle = v;
                        if (canDrive) {
                            hero->mounted = 1;
                            vehicle_event_send(v, hero->id, 0, online_session_state.sound);
                        } else {
                            hero->mounted = 2;
                            vehicle_event_send(v, hero->id, 1, online_session_state.sound);
                        }
                    } else if (canDrive) {
                        if (v->flags & 0x1000000) {
                            if (info->enterMessage != 0) {
                                show(hero, v, info->enterMessage);
                            } else {
                                prompt_claim(hero->index, 7, 0x25AD);
                            }
                        } else if (info->enterMessage != 0) {
                            show(hero, v, info->enterMessage);
                        } else {
                            prompt_claim(hero->index, 7, 0x8C2);
                        }
                    } else if (info->otherMessage != 0) {
                        show(hero, v, info->otherMessage);
                    } else {
                        prompt_claim(hero->index, 7, 0x8C3);
                    }
                }
            }
        }
    }
}
