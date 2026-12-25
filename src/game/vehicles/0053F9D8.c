#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 is_online_game;
extern s32 *hero_count_ptr;
extern u8 local_heroes[];

typedef struct Type2 {
    u8 pad0[0xC8];
    s32 (*fC8)(s32, s32, void *);
} Type2;

typedef struct Type1 {
    u8 pad0[0x2B0];
    s32 f2B0;
    u8 pad1[0x70];
    Type2 *f324;
} Type1;

/* Outside multiplayer, calls the class handler at +0xC8 for the vehicle of the first local hero
   who has one and returns its result; 0 when there is none. */
s32 func_0053F9D8(void) {
    s32 (*handler)(s32, s32, void *);
    s32 hero_count;
    s32 index;
    Type1 *vehicle;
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
                vehicle = *(Type1 **)(var_a0 + 0x2EF4);
                if (vehicle != 0) {
                    handler = vehicle->f324->fC8;
                    if (handler != 0) {
                        return handler(vehicle->f2B0, index, (void *)var_a2);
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
