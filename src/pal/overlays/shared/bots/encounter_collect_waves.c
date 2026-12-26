#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct Group Group;
typedef struct Owner Owner;
typedef struct Moby Moby;

typedef struct {
    s16 id;
    u8 count;
    u8 first;
    s32 object;
    u8 pad8[0x10];
    s32 active;
    u8 pad1C[8];
} Slot;

struct Group {
    u8 pad0[0x50];
    Slot slots[8];
    s32 mode;
    u32 mask;
    s32 f178;
    u8 f17C;
    u8 pad17D;
    s16 f17E;
    u8 pad180[0x18];
    f32 seconds;
    s32 ticks;
    u8 pad1A0[2];
    s16 f1A2;
    u8 pad1A4[4];
    void *head;
    Group *next;
    Owner *owner;
    u8 pad1B4[4];
    s32 serial;
    f32 x, y, height;
    u8 pad1C8[0x12];
    u8 f1DA, f1DB, f1DC;
};

struct Owner {
    u8 pad0[0x3F0];
    Group *groups;
    s32 area;
};

struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    u8 *model;
    Moby *next;
    u8 pad2C[0x70 - 0x2C];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    Group *group;
    u8 padB0[12];
    s16 oclass;
};

extern Moby *D_L01_00222E34;
u16 D_L01_0021E9AC = 0;
extern s32 cuboid_contains_point(void *, s32, s32);

/* Sort groups by X and assign contiguous bits to their active slots. */
void encounter_collect_waves(Owner *owner)
{
    Moby *moby;

    if (!owner)
        return;
    *(s32 *)((u8 *)owner + 0x3F0) = 0;
    for (moby = D_L01_00222E34; moby; moby = moby->next) {
        Group *group;
        Group *prev;
        Group *cur;
        s32 done;
        s32 bit;
        s32 i;

        if (moby->oclass != 0x2112 || !cuboid_contains_point(&moby->position, owner->area, 0))
            continue;
        group = moby->group;
        if (!group)
            continue;
        group->x = vu0_lane_x(moby->position);
        group->y = vu0_lane_y(moby->position);
        group->height = moby->scale / *(f32 *)(moby->model + 0x24) * 3.0f - 2.0f;
        prev = NULL;
        cur = owner->groups;
        done = 0;
        while (!done) {
            if (cur && group->x <= cur->x) {
                prev = cur;
                cur = cur->next;
            } else {
                done = 1;
            }
        }
        if (prev)
            prev->next = group;
        else
            owner->groups = group;
        group->next = cur;
        group->mask = 0;
        group->f178 = 0;
        group->ticks = (s32)(group->seconds * 50.0f);
        group->f1DC = group->mode == -1;
        group->f17C = 0;
        group->f17E = 0;
        group->f1DA = 0;
        group->f1DB = 0;
        group->head = NULL;
        group->f1A2 = 0;
        bit = 0;
        for (i = 0; i < 8; i++) {
            if (group->slots[i].object != -1) {
                group->slots[i].first = bit++;
                group->mask |= 1u << group->slots[i].first;
            } else if (group->slots[i].id != -1) {
                s32 j;

                group->slots[i].first = bit;
                bit += group->slots[i].count;
                for (j = 0; j < group->slots[i].count; j++)
                    group->mask |= 1u << (group->slots[i].first + j);
            }
            group->slots[i].active = 0;
        }
        *(Owner * *)((u8 *)group + 0x1B0) = owner;
        *(s32 *)((u8 *)group + 0x1B8) = ++D_L01_0021E9AC;
    }
}
