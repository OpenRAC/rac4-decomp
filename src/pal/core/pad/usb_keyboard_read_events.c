/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 b[12];
    u16 fC;
    u16 fE;
} Item;

typedef struct {
    u8 pad0[4];
    s16 f4;
    u8 pad6[0xA];
    s32 f10;
    u8 pad14[8];
    s32 f1C;
    u8 f20;
    u8 f21;
    u8 pad22[2];
    u16 f24;
    u16 f26;
    Item items[10];
    Item fC8;
    u64 fD8;
    u8 fE0[0x20];
    s32 f100;
    u8 f104[0xC];
} Entry;

typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[0x10];
    s32 f40;
    s32 f44;
    u8 pad48[0x18];
    s32 f60;
    u8 pad64[0xC];
    u64 f70;
    s32 f78;
    s32 f7C;
    u64 (*f80)(void);
    s32 f84;
    Entry e[4];
} Type1;

typedef struct {
    u16 f0;
    u16 f2;
    Item items[1];
} Out;

extern Type1 usb_input_state;
extern void func_00126BC0(s32);
extern s32 func_00126BE0(s32);
extern s32 func_00154010(void *arg0);
extern void usb_keyboard_clear_events(u8 *a0);

/* Copies the queued key events of keyboard 'handle' to out and empties the queue; with nothing
   queued, repeats the last pressed key (action 3) once the repeat delay has passed. Returns 0 or
   an error code. */
s32 usb_keyboard_read_events(s32 handle, Out *out) {
    Entry *keyboard;
    s32 status;
    u64 now;
    s32 i;

    handle--;
    if (handle > usb_input_state.f40 || handle < 0 || out == NULL) {
        return 0x80000004;
    }
    keyboard = &usb_input_state.e[handle];
    switch (keyboard->f1C) {
    case 4:
        status = 1;
        break;
    case 1:
    case 2:
        status = 0x8000000F;
        break;
    case 6:
        status = 0x80000006;
        break;
    default:
        status = 0x80000000;
        break;
    }
    if (status != 1) {
        return status;
    }
    if (keyboard->f10 != 0) {
        return keyboard->f10;
    }
    now = usb_input_state.f80();
    func_00126BE0(usb_input_state.f2C);
    out->f2 = keyboard->f26;
    if (keyboard->f26 != 0) {
        for (i = 0; i < keyboard->f26; i++) {
            out->items[i] = keyboard->items[i];
        }
        keyboard->fC8 = keyboard->items[keyboard->f26 - 1];
        keyboard->fD8 = now + usb_input_state.f78;
    } else if (usb_input_state.f60 != 0 && keyboard->fC8.fC == 1 && now >= keyboard->fD8
               && func_00154010(&keyboard->fC8) == 0) {
        out->items[0] = keyboard->fC8;
        out->f2 = 1;
        out->items[0].fC = 3;
        keyboard->fD8 = now + usb_input_state.f70;
    }
    out->f0 = 0;
    usb_keyboard_clear_events((u8 *)keyboard);
    func_00126BC0(usb_input_state.f2C);
    return 0;
}
