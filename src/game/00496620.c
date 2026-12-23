#include "common.h"

extern void *func_004964F0(void);
extern void func_00496500(void);
extern void *func_00496558(s32 arg0);
extern void func_00496B68();
extern void *func_004A2958(void);
extern void *func_004A2990(s32 arg0);
extern void *func_004A2A18(void);
extern void *func_004A2A48(s32 arg0);
extern void func_004FF8D0(u8 **a0, s32 a1);
extern void func_004FF8F0(u8 **a0, s32 a1);
extern s32 func_004FFA48(u8 **arg0, u32 arg1);
extern s32 func_00500E20(void *arg0, s32 arg1, void *arg2);
extern void *func_005010E0(void);
extern s32 func_005011C0(void *arg0, u32 arg1, s32 arg2);
extern s32 func_005011F8(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern s32 func_005012C8(s32 *a0, s32 a1);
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

// Set up the five slots and their resource table, then load the five data blocks; returns nonzero when all loaded.
s32 func_00496620(void) {
    s32 ok = 1;
    s32 good;
    u8 *mgr;
    u8 **slot;
    s32 i;

    func_00506C38();
    func_005019C8(0);
    func_005010E0();
    func_00496500();
    mgr = D_222038;
    mgr = *(s32 *)(mgr + 4) == 0 ? func_005010E0() : mgr;
    good = ok != 0;
    for (i = 0; i < 5; i++) {
        func_004FFA48(func_00496558(i), i);
        slot = func_00496558(i);
        func_004FF8D0(slot, (s32)func_004964F0());
        func_004FF8F0(func_00496558(i), 0x20);
        func_005011C0(mgr, i, (s32)func_00496558(i));
    }
    func_00500E20(mgr, 0, func_004A2958());
    func_00500E20(mgr, 1, func_004A2990(0));
    func_00500E20(mgr, 2, func_004A2990(1));
    func_00500E20(mgr, 3, func_004A2990(2));
    func_00500E20(mgr, 4, func_004A2990(3));
    func_00500E20(mgr, 5, func_004A2A18());
    func_00500E20(mgr, 6, func_004A2A48(0));
    func_00500E20(mgr, 7, func_004A2A48(1));
    func_00500E20(mgr, 8, func_004A2A48(1));
    func_00500E20(mgr, 9, func_004A2A48(1));
    ok = good & load(mgr, 0, 0x400, D_2EEDA0, 0x10);
    ok &= load(mgr, 1, 0x2A800, D_2A1CE0, 0x70);
    ok &= load(mgr, 2, 0x2000, D_2EF1A0, 0xC0);
    ok &= load(mgr, 3, 0x2000, D_2F11A0, 0x70);
    ok &= load(mgr, 4, 0x228C0, D_2CC4E0, 0x210);
    func_005012C8((s32 *)mgr, 0);
    func_00496B68(1);
    func_00501B28(1.0f, 1.0f);
    return ok;
}
