#include "common.h"
#include "names/core.h"

extern void libc_memset(void *, s32, s32);
extern s32 func_0077A740(void);
extern s32 func_0077A748(void);
extern s32 func_0077A758(void);
extern s32 func_L00_0069D028(s32, s32);
extern void *func_L00_0070A0C8(void *arg0);
extern void *func_L00_0070A138(void *arg0);
extern s32 func_L00_0071B3C8();
extern void func_L00_0071BE28(s32 arg0, s32 arg1, u32 arg2);
extern void func_L00_0071BEB8(void *, s32, s32, s32, u32);
extern s8 D_00220A20;
extern s8 D_00220A21;

typedef void (*VFn)(void *, s32, s32);

// Sets up the part's widgets, clears its counters and raises two flags.
void func_L00_0075FED0(u8 *a0) {
    u8 *o;

    func_L00_0071BE28((s32)a0, 0x31, 0xFFFFFFFF);
    func_L00_0069D028(*(s32 *)(a0 + 0x240) | 7, 0);
    func_L00_0069D028(*(s32 *)(a0 + 0x240) | 8, 0);
    func_L00_0069D028(*(s32 *)(a0 + 0x240) | 6, 0);
    func_L00_0069D028(*(s32 *)(a0 + 0x240) | 0x1A, 0);
    func_L00_0069D028(*(s32 *)(a0 + 0x240) | 0x1B, 0);
    func_L00_0069D028(*(s32 *)(a0 + 0x240) | 0x19, 0);
    func_L00_0071B3C8(a0);
    func_L00_0071BEB8(a0, 0x47, 1, 0x2E, 0x2D);

    o = *(u8 **)(a0 + 0xB8);
    (*(VFn *)(*(u8 **)(o + 0x58) + 0x20))(o, 1, 0);
    o = *(u8 **)(a0 + 0xC0);
    (*(VFn *)(*(u8 **)(o + 0x58) + 0x20))(o, 1, 0);
    o = *(u8 **)(a0 + 0xC8);
    (*(VFn *)(*(u8 **)(o + 0x58) + 0x20))(o, 1, 0);
    o = *(u8 **)(a0 + 0xD0);
    (*(VFn *)(*(u8 **)(o + 0x58) + 0x20))(o, 1, 0);

    *(s32 *)(a0 + 0x268) = func_0077A740();
    *(s32 *)(a0 + 0x26C) = func_0077A748();
    *(s32 *)(a0 + 0x270) = func_0077A758();

    if (*(s32 *)(a0 + 0xA4) != 0x1D) {
        *(s32 *)(a0 + 0x230) = 0xC;
        *(u8 *)(a0 + 0xBB4A) = 0;
        *(s32 *)(a0 + 0x274) = 0;
        *(s32 *)(a0 + 0x260) = 0;
        *(s32 *)(a0 + 0x264) = 0;
        *(u8 *)(a0 + 0x27C) = 0;
        *(u8 *)(a0 + 0x27D) = 0;
        *(u8 *)(a0 + 0x27E) = 0;
        *(u8 *)(a0 + 0x27F) = 0;
        *(s32 *)(a0 + 0x278) = -1;
        libc_memset(a0 + 0xBB54, 0, 0xF0);
        libc_memset(a0 + 0xBC44, 0, 0x5A);
    }

    o = *(u8 **)(a0 + 0xB0);
    (*(VFn *)(*(u8 **)(o + 0x58) + 0x20))(o, 1, 0);
    o = *(u8 **)(a0 + 0xB4);
    (*(VFn *)(*(u8 **)(o + 0x58) + 0x20))(o, 1, 0);

    D_00220A20 = 1;
    D_00220A21 = 1;
    func_L00_0070A0C8(*(void **)(a0 + 0xB4));
    func_L00_0070A138(*(void **)(a0 + 0xB0));
}
