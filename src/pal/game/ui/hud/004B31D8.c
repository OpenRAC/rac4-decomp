#include "pal/menu_flow.h"
#include "pal/player_slots.h"
#include "pal/record_003D6498.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern s32 *hero_count_ptr;
extern u8 *func_00511CC0(s32);
extern void func_00498090(s32, s32, s32);
extern void func_004B5210(void);
extern void func_004B33E8(void);
extern void func_004B34D8(void);
extern void func_004B35B8(void);
extern void func_004B38A0(void);
extern void func_004B39A0(void);
extern void func_004B3B48(void);
extern void func_004B3CD0(void);
extern void func_004B4DC0(void);
extern void func_004B3DB8(void);
extern void func_004B2F58(void);
extern void func_004B4098(void);
extern void func_004B4588(void);
extern void func_004B4A70(void);
extern void func_004B4CA8(void);
extern void func_00502520(u8 *);
extern void func_004B5930(void);

// Calls func_00439550 for each present player of `hero_list` and func_00498090 for each
// entry counted by *`hero_count_ptr`; then, unless `results_screen_state`'s countdown (+0x7C) is running, runs
// the step for its state (+0) and finally func_004B5930.
void func_004B31D8(u8 *arg) {
    s32 i;
    u8 *p;

    for (i = 0, p = hero_list[0]; i < PAL_PLAYER_SLOT_COUNT; p = hero_list[++i]) {
        if (p != NULL) {
            func_00439550(i, *(u8 **)(p + 0x2F00));
        }
    }
    for (i = 0; i < *hero_count_ptr; i++) {
        *(s16 *)(func_00511CC0(i) + 0x3BA) = 5;
        func_00498090(i, 5, 2);
    }
    if (results_screen_state.timer != 0) {
        results_screen_state.timer--;
    } else {
        switch (results_screen_state.state) {
        case 0:
            func_004B5210();
            results_screen_state.state = 1;
            break;
        case 1:
            func_004B33E8();
            break;
        case 2:
            func_004B34D8();
            break;
        case 3:
            func_004B35B8();
            break;
        case 4:
            func_004B38A0();
            break;
        case 5:
            func_004B39A0();
            break;
        case 6:
            func_004B3B48();
            break;
        case 7:
            func_004B3CD0();
            break;
        case 8:
            func_004B4DC0();
            results_screen_state.state = 9;
            break;
        case 9:
            func_004B3DB8();
            break;
        case 10:
            func_004B2F58();
            break;
        case 11:
            func_004B4098();
            break;
        case 12:
            func_004B4588();
            break;
        case 13:
            func_004B4A70();
            break;
        case 15:
            func_004B4CA8();
            break;
        case 16:
            func_00502520(arg);
            break;
        }
    }
    func_004B5930();
}
