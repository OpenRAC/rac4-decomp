#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

s32 func_005F4610(void *, s32, s32);
s32 func_L00_006AC888(void *, s32, s32);
extern s32 is_multiplayer;
typedef struct Type2 { u8 pad0[0x34]; u16 f34; u8 pad36[0x31]; u8 f67; } Type2;
typedef struct Type3 { u8 pad0[0x3C]; s32 f3C; } Type3;
typedef struct Type4 { u8 pad0[0x32]; u8 f32; } Type4;
typedef struct Vehicle {
    u8 pad0[0x2B0]; Type2 *moby;
    u8 pad2B4[4];
    Type2 *driver; Type2 *passenger;
    u8 pad2C0[0x28]; f32 health;
    u8 pad2EC[0x20]; s32 f30C;
    u8 pad310[0x14]; Type3 *f324;
} Vehicle;
extern Type4 *match_rules;

/* Adds the map marker of a vehicle in the color of its team or of who is in it, unless the vehicle is destroyed or
   hidden. */
void vehicle_add_map_marker(Vehicle *arg0) {
    Type2 *obj;
    Type2 *other;
    s32 id;
    s32 mode;
    u8 kind;

    if (arg0->health <= 0.0f) {
        return;
    }
    obj = arg0->moby;
    if (obj == NULL) {
        return;
    }
    kind = obj->f67;
    if (kind == 10 || kind == 7 || kind == 8) {
        return;
    }
    if (obj->f34 & 1) {
        return;
    }
    if (is_multiplayer == 1) {
        mode = arg0->f30C;
        id = (mode != 10) ? mode : -1;
        if (match_rules->f32 != 0) {
            if ((other = arg0->driver) != NULL || (other = arg0->passenger, id = -1, other != NULL)) {
                id = func_L00_006AC888(other, mode, id);
            }
        }
        mode = arg0->f324->f3C;
        if (mode == 0) {
            func_005F4610(arg0->moby, 8, id);
        } else {
            func_005F4610(arg0->moby, mode, id);
        }
    } else {
        if (arg0->driver != NULL || arg0->passenger != NULL) {
            id = 2;
        } else {
            id = 10;
        }
        mode = arg0->f324->f3C;
        if (mode != 0) {
            func_005F4610(arg0->moby, mode, id);
        } else {
            func_005F4610(arg0->moby, 8, id);
        }
    }
}
