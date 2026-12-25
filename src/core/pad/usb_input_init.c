/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_printf(const char *fmt, ...);
extern int func_00126BA0();
void func_00154070(s32);
void func_00154178(void);
void func_00155070(void);
void func_00155260(void *, s32, s32);
extern u8 D_0016F900[];
extern u8 D_001A44F0[];
extern u8 D_001A4568[];
extern u8 D_001A45B0[];
extern void func_00155038(void);

typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    u8 pad30[4];
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    u8 pad48[0x18];
    s32 f60;
    u8 pad64[0xC];
    s64 f70;
    s32 f78;
    void *f7C;
    void *f80;
    s32 f84;
} Type1;
extern Type1 usb_input_state;

/* Starts the keyboard and mouse library with up to 4 of each, sets auto-repeat (delay 500,
   interval 100), loads the key table and binds the server. time_func supplies the repeat clock,
   or a default is used when null. Returns 0, or 0x80000000 if already started. */
s32 usb_input_init(s32 max_keyboards, s32 max_mice, s32 priority, void *time_func) {
    s32 sema_params[8];
    s32 sema;

    if (usb_input_state.f34 != 0) {
        libc_printf((const char *)D_001A4568);
        return 0x80000000;
    }
    libc_printf((const char *)D_001A45B0, 1, 8, 8, priority);
    if (max_mice >= 5) {
        max_mice = 4;
    }
    if (max_keyboards >= 5) {
        max_keyboards = 4;
    }
    usb_input_state.f40 = max_keyboards;
    usb_input_state.f44 = max_mice;
    usb_input_state.f70 = 0x64;
    usb_input_state.f78 = 0x1F4;
    usb_input_state.f60 = 1;
    if (D_0016F900 != NULL) {
        usb_input_state.f84 = 0x4B;
        usb_input_state.f7C = D_0016F900;
        func_00155260(D_0016F900, 0, 0x4A);
    }
    usb_input_state.f38 = 0;
    usb_input_state.f3C = 0;
    sema_params[2] = 1;
    sema_params[1] = 1;
    sema = func_00126BA0(sema_params);
    usb_input_state.f2C = sema;
    if (sema == -1) {
        libc_printf((const char *)D_001A44F0);
        for (;;) {
        }
    }
    func_00154178();
    if (time_func == NULL) {
        func_00155070();
        usb_input_state.f80 = (void *)func_00155038;
    } else {
        usb_input_state.f80 = time_func;
    }
    func_00154070(priority);
    usb_input_state.f34 = 1;
    return 0;
}
