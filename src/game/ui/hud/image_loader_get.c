#include "common.h"
#include "names/game.h"

extern void *func_004A2AD0(void *arg0);
extern s32 D_307920_[];
#define D_307920 (D_307920_[0])

volatile s32 D_002215D8 = 0;

/* Returns one of the four image loaders, initializing all of them on first use. */
void *image_loader_get(s32 index) {
    void *var_s1;
    s32 var_s0;

    if (!D_002215D8) {
        var_s1 = (void *)&D_307920;
        var_s0 = 3;
        do {
            func_004A2AD0(var_s1);
            var_s1 = (void *)((u32)var_s1 + 0x20);
            var_s0 -= 1;
        } while (var_s0 != -1);
        D_002215D8 = 1;
    }
    return (void *)((u32)&D_307920 + (index << 5));
}
