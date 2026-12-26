#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 *moby_array;
extern u8 *moby_active_list;
extern s32 moby_aim_candidates[];
extern char D_1170D0[];
extern void func_L00_005E0158(void *);
extern void func_L00_005E0808(void *);
extern void func_L00_005E4118(void *);
extern void func_L00_00678CD0(void *);

/* Relinks the list of active mobys, then runs func_L00_005E0158 and, for some, func_L00_005E0808
   on each, and then each moby's update function and func_L00_005E4118. */
void moby_update_all(void) {
    u8 *moby;
    u8 *previous;
    u8 *active;
    u8 state;
    u16 mode_bits;
    u64 flags;
    void (*update)(void *);

    func_L00_00678CD0(D_1170D0);
    moby_active_list = 0;
    moby_aim_candidates[0] = 0;
    moby = moby_array;
    state = moby[0x20];
    previous = 0;
    if (state != 0xFF) {
        for (;;) {
            if ((state & 0x80) == 0 && (*(u16 *)(moby + 0x34) & 0x2) == 0) {
                if (previous != 0) {
                    *(u8 **)(previous + 0x28) = moby;
                } else {
                    moby_active_list = moby;
                }
                previous = moby;
            }
            moby += 0x100;
            state = moby[0x20];
            if (state == 0xFF) {
                break;
            }
        }
    }
    if (previous != 0) {
        *(u8 **)(previous + 0x28) = 0;
    }
    active = moby_active_list;
    if (active != 0) {
        for (;;) {
            mode_bits = *(u16 *)(active + 0x34);
            if ((mode_bits & 0x40) == 0) {
                func_L00_005E0158(active);
                flags = *(u64 *)(active + 0x50);
                if ((flags & 0x0000A00000000000LL) == 0x0000200000000000LL) {
                    if (active[0x31] != 0 || (active[0x55] & 0x40) == 0) {
                        func_L00_005E0808(active);
                    }
                }
            }
            active = *(u8 **)(active + 0x28);
            if (active == 0) {
                break;
            }
        }
        active = moby_active_list;
        if (active != 0) {
            for (;;) {
                if ((s8)active[0x20] >= 0) {
                    update = *(void (**)(void *))(active + 0xA8);
                    if (update != 0 && (*(u16 *)(active + 0x34) & 0x2) == 0) {
                        update(active);
                    }
                    if ((*(u16 *)(active + 0x34) & 0x4) == 0) {
                        func_L00_005E4118(active);
                    }
                }
                active = *(u8 **)(active + 0x28);
                if (active == 0) {
                    break;
                }
            }
        }
    }
}
