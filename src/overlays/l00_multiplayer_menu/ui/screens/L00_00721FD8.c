/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"

extern s32 func_L00_005C9F50(s32 arg0);
extern s32 func_L00_0069D028(s32, s32);
extern void *func_L00_0070A0C8(void *arg0);
extern void *func_L00_0070A138(void *arg0);
extern void func_L00_0071B3C8(void *arg0);
extern void func_L00_0071BE28(s32 arg0, s32 arg1, u32 arg2);
extern void func_L00_0071BEB8(void *, s32, s32, s32, u32);
extern int func_L00_00767A50(void *, int);
extern s8 D_00220A20[];
extern s8 D_00220A21[];
extern s32 mp_session[];

/* Sets up the clan message screen's widgets, registers its two header widgets and clears the
   message view state, then reloads the clan. */
void func_L00_00721FD8(void *screen) {
    void *temp_a0;
    void *temp_s0;

    func_L00_0071BE28((s32)screen, 0x14, 0xFFFFFFFF);
    func_L00_0071BEB8(screen, 0, 1, 9, 10);
    func_L00_0071BEB8(screen, 1, 2, 3, 0xFFFFFFFF);
    func_L00_0069D028(*(s32 *)((u8 *)screen + 0x240) | 0x10, 0);
    func_L00_0069D028(*(s32 *)((u8 *)screen + 0x240) | 0x11, 0);
    func_L00_0069D028(*(s32 *)((u8 *)screen + 0x240) | 0xF, 0);
    func_L00_0071B3C8(screen);
    temp_s0 = *(void **)((u8 *)*(void **)((u8 *)screen + 0xB8) + 0x58);
    ((void (*)(void *, s32))*(void **)((u8 *)temp_s0 + 0xE8))(*(void **)((u8 *)screen + 0xB8), func_L00_005C9F50(0x1010));
    temp_a0 = *(void **)((u8 *)screen + 0xB8);
    ((void (*)(void *, s32, s32))*(void **)((u8 *)*(void **)((u8 *)temp_a0 + 0x58) + 0x20))(temp_a0, 3, 0);
    temp_a0 = *(void **)((u8 *)screen + 0xB8);
    ((void (*)(void *, s32))*(void **)((u8 *)*(void **)((u8 *)temp_a0 + 0x58) + 0x54))(temp_a0, 0);
    temp_a0 = *(void **)((u8 *)screen + 0xC4);
    ((void (*)(void *, s32))*(void **)((u8 *)*(void **)((u8 *)temp_a0 + 0x58) + 0xE8))(temp_a0, 0);
    temp_a0 = *(void **)((u8 *)screen + 0xC0);
    ((void (*)(void *, s32, s32))*(void **)((u8 *)*(void **)((u8 *)temp_a0 + 0x58) + 0x20))(temp_a0, 1, 0);
    temp_a0 = *(void **)((u8 *)screen + 0xB4);
    ((void (*)(void *, s32, s32))*(void **)((u8 *)*(void **)((u8 *)temp_a0 + 0x58) + 0x20))(temp_a0, 1, 0);
    temp_a0 = *(void **)((u8 *)screen + 0xB0);
    ((void (*)(void *, s32, s32))*(void **)((u8 *)*(void **)((u8 *)temp_a0 + 0x58) + 0x20))(temp_a0, 1, 0);
    D_00220A20[0] = 1;
    D_00220A21[0] = 1;
    func_L00_0070A0C8(*(void **)((u8 *)screen + 0xB0));
    func_L00_0070A138(*(void **)((u8 *)screen + 0xB4));
    *(s32 *)((u8 *)screen + 0x268) = 0;
    *(s32 *)((u8 *)screen + 0x260) = 0;
    func_L00_00767A50(*(void **)((u8 *)mp_session[0] + 0x3C), 0);
    *(u8 *)((u8 *)screen + 0x264) = 1;
    *(u8 *)((u8 *)screen + 0x274) = 0;
}
