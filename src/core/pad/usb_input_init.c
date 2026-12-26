/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 libc_printf(const char *fmt, ...);
extern int create_sema();
void usb_input_thread_start(s32);
void usb_input_bind_server(void);
void usb_input_timer_start(void);
void usb_keyboard_sort_key_table(void *, s32, s32);
extern u8 usb_keyboard_key_table[];
extern u8 str_lgkbmlib_create_sema_error_creating_device[];
extern u8 str_lg_kb_minit_error_init_already[];
extern u8 usb_input_version_format[];
extern void usb_input_get_time(void);

typedef struct {
    u8 pad0[0x2C];
    s32 lock_sema;
    u8 pad30[4];
    s32 started;
    s32 f38;
    s32 f3C;
    s32 max_keyboards;
    s32 max_mice;
    u8 pad48[0x18];
    s32 repeat_enabled;
    u8 pad64[0xC];
    s64 repeat_interval;
    s32 repeat_delay;
    void *key_table;
    void *get_time;
    s32 key_table_count;
} UsbInputState;
extern UsbInputState usb_input_state;

/* Starts the keyboard and mouse library with up to 4 of each, sets auto-repeat (delay 500,
   interval 100), loads the key table and binds the server. time_func supplies the repeat clock,
   or a default is used when null. Returns 0, or 0x80000000 if already started. */
s32 usb_input_init(s32 max_keyboards, s32 max_mice, s32 priority, void *time_func) {
    s32 sema_params[8];
    s32 sema;

    if (usb_input_state.started != 0) {
        libc_printf((const char *)str_lg_kb_minit_error_init_already);
        return 0x80000000;
    }
    libc_printf((const char *)usb_input_version_format, 1, 8, 8, priority);
    if (max_mice >= 5) {
        max_mice = 4;
    }
    if (max_keyboards >= 5) {
        max_keyboards = 4;
    }
    usb_input_state.max_keyboards = max_keyboards;
    usb_input_state.max_mice = max_mice;
    usb_input_state.repeat_interval = 0x64;
    usb_input_state.repeat_delay = 0x1F4;
    usb_input_state.repeat_enabled = 1;
    if (usb_keyboard_key_table != NULL) {
        usb_input_state.key_table_count = 0x4B;
        usb_input_state.key_table = usb_keyboard_key_table;
        usb_keyboard_sort_key_table(usb_keyboard_key_table, 0, 0x4A);
    }
    usb_input_state.f38 = 0;
    usb_input_state.f3C = 0;
    sema_params[2] = 1;
    sema_params[1] = 1;
    sema = create_sema(sema_params);
    usb_input_state.lock_sema = sema;
    if (sema == -1) {
        libc_printf((const char *)str_lgkbmlib_create_sema_error_creating_device);
        for (;;) {
        }
    }
    usb_input_bind_server();
    if (time_func == NULL) {
        usb_input_timer_start();
        usb_input_state.get_time = (void *)usb_input_get_time;
    } else {
        usb_input_state.get_time = time_func;
    }
    usb_input_thread_start(priority);
    usb_input_state.started = 1;
    return 0;
}
