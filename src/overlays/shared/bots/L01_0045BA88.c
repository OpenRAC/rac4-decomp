#include "common.h"

extern void func_L00_005B0038(void *, void *, s32);
extern void *func_L00_005BD3C0(s16);
extern s32 func_L00_0066D220(s32, s32, void *);
extern void func_L01_0045B6A0(void *);
extern void func_L01_0045C4F8(void);
extern s32 D_222A98;

// Refresh the object, make sure its handle at +0x620 is live (allocating one if not), then register the callback.
void func_L01_0045BA88(u8 *arg0) {
    u8 *data = *(u8 **)(arg0 + 0xAC);
    u8 *p;
    s32 ok;

    func_L01_0045B6A0(arg0);
    if (*(s32 *)(*(u8 **)(data + 0x5F0) + 0x50) != 0) {
        return;
    }
    ok = 0;
    p = func_L00_005BD3C0(*(s16 *)(data + 0x620));
    if (p != 0 && arg0 == *(u8 **)(p + 0x1C)) {
        ok = *(u8 *)(p + 0x10) != 0;
    }
    if (!ok) {
        *(s32 *)(data + 0x620) = func_L00_0066D220(0xB, 4, arg0);
    }
    func_L00_005B0038(&D_222A98, func_L01_0045C4F8, (s32)arg0);
}
