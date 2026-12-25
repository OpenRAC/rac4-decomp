/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 unk0[5];
    s32 f14;
    s32 unk18;
    s32 f1C;
    char pad[0xF0];
} EntryA;

typedef struct {
    s32 unk0[5];
    s32 f14;
    s32 unk18;
    s32 f1C;
    char pad[0x48];
} EntryB;

typedef struct {
    char pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
    char pad3C[4];
    s32 countA;
    s32 countB;
    char pad48[8];
    s32 f50;
    s32 f54;
    char pad58[0x30];
    EntryA a[4];
    EntryB b[4];
} Big;

extern Big usb_input_state;
extern void libc_memset(void *, s32, s32);
extern s32 func_001269B0(s32);
extern s32 func_001269F0(s32);
extern void func_00126B10(s32);
extern int func_00126BB0();
extern void func_00126BC0(s32);
extern s32 usb_keyboard_close(s32);
extern s32 func_00154F70(s32);

/* Shuts the keyboard and mouse library down: closes every open device, ends the thread, deletes
   the semaphores and clears the slots. Returns 0. */
s32 usb_input_shutdown(void)
{
    s32 i;

    i = 0;
    for (i = 0; i < usb_input_state.countA; i++) {
        EntryA *slot = &usb_input_state.a[i];
        if (slot->f1C == 4)
            usb_keyboard_close(slot->f14);
    }
    i = 0;
    for (i = 0; i < usb_input_state.countB; i++) {
        EntryB *slot = &usb_input_state.b[i];
        if (slot->f1C == 4)
            func_00154F70(slot->f14);
    }
    usb_input_state.f38 = 1;
    if (usb_input_state.f30 != 0) {
        func_00126B10(usb_input_state.f30);
        func_00126BC0(usb_input_state.f28);
        func_001269F0(usb_input_state.f30);
        func_001269B0(usb_input_state.f30);
        usb_input_state.f30 = 0;
    }
    if (usb_input_state.f2C != 0) {
        func_00126BB0(usb_input_state.f2C);
        usb_input_state.f2C = 0;
    }
    if (usb_input_state.f28 != 0) {
        func_00126BB0(usb_input_state.f28);
        usb_input_state.f28 = 0;
    }
    libc_memset(usb_input_state.a, 0, 0x440);
    libc_memset(usb_input_state.b, 0, 0x1A0);
    usb_input_state.f50 = 0;
    usb_input_state.f54 = 0;
    usb_input_state.f34 = 0;
    return 0;
}
