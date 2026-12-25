#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern void *func_00497148(void);
extern void func_00497158(void);
extern void *func_004971B0(s32 arg0);
extern void func_004977C0();
extern void *func_004A36B8(void);
extern void *func_004A36F0(s32 arg0);
extern void *func_004A3778(void);
extern void *func_004A37A8(s32 arg0);
extern void func_00500940(u8 **a0, s32 a1);
extern void func_00500960(u8 **a0, s32 a1);
extern s32 func_00500AB8(u8 **arg0, u32 arg1);
extern s32 func_00501E90(void *arg0, s32 arg1, void *arg2);
extern void *func_00502150(void);
extern s32 func_00502230(void *arg0, u32 arg1, s32 arg2);
extern s32 func_00502268(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 gui_manager_select_page(s32 *a0, s32 a1);
extern void func_00502A38(s32 arg0);
extern void func_00502B98(f32 fparg0, f32 fparg1);
extern s32 func_00507CD0__pal(void);

extern u8 gui_manager[];
extern u8 D_002A1DE0[];
extern u8 D_002CC5E0[];
extern u8 D_002EEEA0[];
extern u8 D_002EF2A0[];
extern u8 D_002F12A0[];

static __inline__ s32 load(void *mgr, s32 slot, s32 size, void *buf, s32 count) {
    return func_00502268(mgr, slot, size, (s32)buf, count) != 0;
}

/* Sets up the five interface slots, registers their resources and ten element sources with the
   manager and loads five data blocks. Returns nonzero when all loads succeed. */
s32 func_00497278(void) {
    s32 ok = 1;
    s32 good;
    u8 *manager;
    u8 **slot;
    s32 i;

    func_00507CD0__pal();
    func_00502A38(1);
    func_00502150();
    func_00497158();
    manager = gui_manager;
    manager = *(s32 *)(manager + 4) == 0 ? func_00502150() : manager;
    good = ok != 0;
    for (i = 0; i < 5; i++) {
        func_00500AB8(func_004971B0(i), i);
        slot = func_004971B0(i);
        func_00500940(slot, (s32)func_00497148());
        func_00500960(func_004971B0(i), 0x20);
        func_00502230(manager, i, (s32)func_004971B0(i));
    }
    func_00501E90(manager, 0, func_004A36B8());
    func_00501E90(manager, 1, func_004A36F0(0));
    func_00501E90(manager, 2, func_004A36F0(1));
    func_00501E90(manager, 3, func_004A36F0(2));
    func_00501E90(manager, 4, func_004A36F0(3));
    func_00501E90(manager, 5, func_004A3778());
    func_00501E90(manager, 6, func_004A37A8(0));
    func_00501E90(manager, 7, func_004A37A8(1));
    func_00501E90(manager, 8, func_004A37A8(1));
    func_00501E90(manager, 9, func_004A37A8(1));
    ok = good & load(manager, 0, 0x400, D_002EEEA0, 0x10);
    ok &= load(manager, 1, 0x2A800, D_002A1DE0, 0x70);
    ok &= load(manager, 2, 0x2000, D_002EF2A0, 0xC0);
    ok &= load(manager, 3, 0x2000, D_002F12A0, 0x70);
    ok &= load(manager, 4, 0x228C0, D_002CC5E0, 0x210);
    gui_manager_select_page((s32 *)manager, 0);
    func_004977C0(1);
    func_00502B98(1.0f, 1.0f);
    return ok;
}
