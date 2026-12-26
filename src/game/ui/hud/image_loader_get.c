#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void *image_loader_init(void *arg0);
extern s32 image_loaders_short_view[];
#define D_307920 (D_307920_[0])

volatile s32 image_loaders_initialized = 0;

/* Returns one of the four image loaders, initializing all of them on first use. */
void *image_loader_get(s32 index) {
    void *var_s1;
    s32 var_s0;

    if (!image_loaders_initialized) {
        var_s1 = (void *)&image_loaders;
        var_s0 = 3;
        do {
            image_loader_init(var_s1);
            var_s1 = (void *)((u32)var_s1 + 0x20);
            var_s0 -= 1;
        } while (var_s0 != -1);
        image_loaders_initialized = 1;
    }
    return (void *)((u32)&image_loaders + (index << 5));
}
