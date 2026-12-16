/* cflags: -G8 */
#include "common.h"

typedef struct {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[0x20 - 0x14];
    s32 *items;
    u8 pad24[0x30 - 0x24];
} Zone;

typedef struct {
    u8 pad0[0x20];
    Zone zones[1];
} ZoneTable;

typedef struct {
    u8 pad0[0x4E];
    u8 inside;
    u8 pad4F[0x58 - 0x4F];
    s32 exit_zone;
    s32 enter_zone;
    u8 pad60[4];
    f32 level;
} State;

typedef struct {
    u8 pad0[0xAC];
    State *state;
} Moby;

typedef struct {
    u8 data[0x470];
} Player;

Moby *D_00220B70 = 0;
extern Player D_00230280[];
extern ZoneTable *D_00222C18;
extern s32 func_00472518(Player *, s32, void *);

void func_L01_003CEA50(s32 player)
{
    u8 buf[0x10];
    State *s;
    Player *p;
    Zone *z;
    s32 i;

    if (D_00220B70 == 0) {
        return;
    }
    s = D_00220B70->state;
    p = &D_00230280[player];
    if (s->enter_zone != -1) {
        z = &D_00222C18->zones[s->enter_zone];
        for (i = 0; i < z->count; i++) {
            if (func_00472518(p, z->items[i], buf)) {
                s->inside = 1;
                s->level = 1.0f;
                return;
            }
        }
    }
    if (s->exit_zone != -1) {
        z = &D_00222C18->zones[s->exit_zone];
        for (i = 0; i < z->count; i++) {
            if (func_00472518(p, z->items[i], buf)) {
                s->inside = 0;
                *(s32 *)&s->level = 0;
                return;
            }
        }
    }
}
