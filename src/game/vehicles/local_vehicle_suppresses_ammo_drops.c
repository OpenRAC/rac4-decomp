#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 is_online_game;
extern s32 *hero_count_ptr;
extern u8 local_heroes[];

typedef struct VehicleClassHooks {
    u8 pad0[0xC8];
    s32 (*fC8)(s32, s32, void *);
} VehicleClassHooks;

typedef struct Vehicle {
    u8 pad0[0x2B0];
    s32 moby;
    u8 pad1[0x70];
    VehicleClassHooks *class_hooks;
} Vehicle;

/* Outside multiplayer, calls the class handler at +0xC8 for the vehicle of the first local hero
   who has one and returns its result; 0 when there is none. */
s32 local_vehicle_suppresses_ammo_drops(void) {
    s32 (*handler)(s32, s32, void *);
    s32 hero_count;
    s32 index;
    Vehicle *vehicle;
    u8 *var_a0;
    u8 *var_a2;

    if (is_online_game == 1) {
        return 0;
    } else {
        var_a0 = local_heroes;
        hero_count = *hero_count_ptr;
        index = 0;
        if (hero_count > 0) {
            var_a2 = var_a0;
            for (;;) {
                vehicle = *(Vehicle **)(var_a0 + 0x2EF4);
                if (vehicle != 0) {
                    handler = vehicle->class_hooks->fC8;
                    if (handler != 0) {
                        return handler(vehicle->moby, index, (void *)var_a2);
                    }
                    return 0;
                }
                var_a2 += 0x31F0;
                index += 1;
                var_a0 = var_a2;
                if (index >= hero_count) {
                    return 0;
                }
            }
        }
        return 0;
    }
}
