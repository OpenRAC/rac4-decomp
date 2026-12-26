/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef void (*Handler)(void *, void *);

#include "pal/l01_0046DD08.h"
extern void func_00474368(void *, s32, s32);
extern void sound_stop_moby_voices(void *, s32);
extern void moby_pool_release_pal(void *);
extern void moby_set_far_drawing(void *, f32, f32, f32);
extern u8 D_003AA270[];

// Step an object's state (byte 0x20): set its flags and mode, or wait until the counter at 0x6A reaches 501 in state 3 before doing so.
void class_205c_update(u8 *arg0) {
    switch (arg0[0x20]) {
    case 0: {
        Handler *h = class_vtable_get(0x2090, 0, 4);
        if (h != NULL) {
            (*h)(arg0, D_003AA270);
        }
        func_00474368(arg0, 1, -1);
        *(s32 *)(arg0 + 0x98) = 0;
        *(u16 *)(arg0 + 0x34) = (*(u16 *)(arg0 + 0x34) | 0x41) & 0xEFFF;
        sound_stop_moby_voices(arg0, 1);
        *(u16 *)(arg0 + 0x34) |= 2;
        moby_pool_release_pal(arg0);
        break;
    }
    case 1:
        *(s32 *)(arg0 + 0x98) = 0;
        *(u16 *)(arg0 + 0x34) = (*(u16 *)(arg0 + 0x34) | 0x41) & 0xEFFF;
        sound_stop_moby_voices(arg0, 1);
        *(u16 *)(arg0 + 0x34) |= 2;
        break;
    case 2:
        moby_set_far_drawing(arg0, 40.0f, -1.0f, 0.0f);
        break;
    case 3:
        if (++*(u16 *)(arg0 + 0x6A) >= 0x1F5) {
            func_00474368(arg0, 1, -1);
            *(s32 *)(arg0 + 0x98) = 0;
            *(u16 *)(arg0 + 0x34) = (*(u16 *)(arg0 + 0x34) | 0x41) & 0xEFFF;
            sound_stop_moby_voices(arg0, 1);
            *(u16 *)(arg0 + 0x34) |= 2;
            moby_pool_release_pal(arg0);
        }
        break;
    }
}
