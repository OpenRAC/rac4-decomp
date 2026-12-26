/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

extern s32 lf_search_module_by_name(char *name);
extern s32 usb_input_shutdown(void);
extern s32 lf_stop_module(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);
extern s32 lf_unload_module(s32 descriptor);
extern s32 libc_printf(const char *fmt, ...);
extern char str_lgkbm[];
extern char str_error_stopping_module[];
extern char str_error_unloading_the_module[];

/* Calls `lf_search_module_by_name` on "Lgkbm"; on success runs `usb_input_shutdown`, then `lf_stop_module` and `lf_unload_module` on the result, printing "Error stopping Module" or "Error Unloading the module" and returning 0x80000000 if either fails. */
s32 usb_input_unload_module(void) {
    s32 out;
    s32 fd;

    fd = lf_search_module_by_name(str_lgkbm);
    if (fd < 0) {
        return 0x80000000;
    }
    usb_input_shutdown();
    if (lf_stop_module(fd, 0, 0, &out) < 0) {
        libc_printf(str_error_stopping_module);
        return 0x80000000;
    }
    if (lf_unload_module(fd) < 0) {
        libc_printf(str_error_unloading_the_module);
        return 0x80000000;
    }
    return 0;
}
