/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"

extern s32 func_0012CB20(char *name);
extern s32 usb_input_shutdown(void);
extern s32 func_0012C888(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);
extern s32 func_0012CA90(s32 descriptor);
extern s32 libc_printf(const char *fmt, ...);
extern char D_001A45A8[];
extern char D_001A45B0__pal[];
extern char D_001A45C8[];

/* Calls func_0012CB20 on "Lgkbm"; on success runs `usb_input_shutdown`, then func_0012C888 and func_0012CA90 on the result, printing "Error stopping Module" or "Error Unloading the module" and returning 0x80000000 if either fails. */
s32 func_00154AC8__pal(void) {
    s32 out;
    s32 fd;

    fd = func_0012CB20(D_001A45A8);
    if (fd < 0) {
        return 0x80000000;
    }
    usb_input_shutdown();
    if (func_0012C888(fd, 0, 0, &out) < 0) {
        libc_printf(D_001A45B0__pal);
        return 0x80000000;
    }
    if (func_0012CA90(fd) < 0) {
        libc_printf(D_001A45C8);
        return 0x80000000;
    }
    return 0;
}
