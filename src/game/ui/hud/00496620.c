#include "common.h"
#include "names/game.h"

extern void *func_004964F0(void);
extern void func_00496500(void);
extern void *func_00496558(s32 arg0);
extern void func_00496B68();
extern void *func_004A2958(void);
extern void *image_loader_get(s32 arg0);
extern void *func_004A2A18(void);
extern void *image_unpacker_get(s32 arg0);
extern void func_004FF8D0(u8 **a0, s32 a1);
extern void func_004FF8F0(u8 **a0, s32 a1);
extern s32 func_004FFA48(u8 **arg0, u32 arg1);
extern s32 func_00500E20(void *arg0, s32 arg1, void *arg2);
extern void *func_005010E0(void);
extern s32 func_005011C0(void *arg0, u32 arg1, s32 arg2);
extern s32 func_005011F8(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 gui_manager_select_page(s32 *a0, s32 a1);
extern void func_005019C8(s32 arg0);
extern void func_00501B28(f32 fparg0, f32 fparg1);
extern s32 func_00506C38(void);

extern u8 D_222038[];
extern u8 D_2A1CE0[];
extern u8 D_2CC4E0[];
extern u8 D_2EEDA0[];
extern u8 D_2EF1A0[];
extern u8 D_2F11A0[];

static __inline__ s32 load(void *mgr, s32 slot, s32 size, void *buf, s32 count) {
    return func_005011F8(mgr, slot, size, (s32)buf, count) != 0;
}

/* Sets up the five interface slots, registers their resources and ten element sources with the
   manager and loads five data blocks. Returns nonzero when all loads succeed. */
s32 func_00496620(void) {
    s32 ok = 1;
    s32 good;
    u8 *manager;
    u8 **slot;
    s32 i;

    func_00506C38();
    func_005019C8(0);
    func_005010E0();
    func_00496500();
    manager = D_222038;
    manager = *(s32 *)(manager + 4) == 0 ? func_005010E0() : manager;
    good = ok != 0;
    for (i = 0; i < 5; i++) {
        func_004FFA48(func_00496558(i), i);
        slot = func_00496558(i);
        func_004FF8D0(slot, (s32)func_004964F0());
        func_004FF8F0(func_00496558(i), 0x20);
        func_005011C0(manager, i, (s32)func_00496558(i));
    }
    func_00500E20(manager, 0, func_004A2958());
    func_00500E20(manager, 1, image_loader_get(0));
    func_00500E20(manager, 2, image_loader_get(1));
    func_00500E20(manager, 3, image_loader_get(2));
    func_00500E20(manager, 4, image_loader_get(3));
    func_00500E20(manager, 5, func_004A2A18());
    func_00500E20(manager, 6, image_unpacker_get(0));
    func_00500E20(manager, 7, image_unpacker_get(1));
    func_00500E20(manager, 8, image_unpacker_get(1));
    func_00500E20(manager, 9, image_unpacker_get(1));
    ok = good & load(manager, 0, 0x400, D_2EEDA0, 0x10);
    ok &= load(manager, 1, 0x2A800, D_2A1CE0, 0x70);
    ok &= load(manager, 2, 0x2000, D_2EF1A0, 0xC0);
    ok &= load(manager, 3, 0x2000, D_2F11A0, 0x70);
    ok &= load(manager, 4, 0x228C0, D_2CC4E0, 0x210);
    gui_manager_select_page((s32 *)manager, 0);
    func_00496B68(1);
    func_00501B28(1.0f, 1.0f);
    return ok;
}
