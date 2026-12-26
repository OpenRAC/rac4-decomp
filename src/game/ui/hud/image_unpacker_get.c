#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void *image_unpacker_init(void *arg0);
extern s32 image_unpackers_short_view[];
#define D_3079A0 (D_3079A0_[0])

volatile s32 image_unpackers_initialized = 0;

/* Returns one of the four image unpackers, initializing all of them on first use. */
void *image_unpacker_get(s32 index) {
    void *var_s1;
    s32 var_s0;

    if (!image_unpackers_initialized) {
        var_s1 = (void *)&image_unpackers;
        var_s0 = 3;
        do {
            image_unpacker_init(var_s1);
            var_s1 = (void *)((u32)var_s1 + 0x14);
            var_s0 -= 1;
        } while (var_s0 != -1);
        image_unpackers_initialized = 1;
    }
    return (void *)((u32)&image_unpackers + (index * 0x14));
}
