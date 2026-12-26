/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

typedef struct {
    s32 unk0[5];
    s32 handle;
    s32 unk18;
    s32 state;
    char pad[0xF0];
} UsbKeyboardSlot;

typedef struct {
    s32 unk0[5];
    s32 handle;
    s32 unk18;
    s32 state;
    char pad[0x48];
} UsbMouseSlot;

typedef struct {
    char pad0[0x28];
    s32 wake_sema;
    s32 lock_sema;
    s32 thread_id;
    s32 started;
    s32 stop_requested;
    char pad3C[4];
    s32 max_keyboards;
    s32 max_mice;
    char pad48[8];
    s32 f50;
    s32 f54;
    char pad58[0x30];
    UsbKeyboardSlot keyboards[4];
    UsbMouseSlot mice[4];
} UsbInputState;

extern UsbInputState usb_input_state;
extern void libc_memset(void *, s32, s32);
extern s32 delete_thread(s32);
extern s32 terminate_thread(s32);
extern void suspend_thread(s32);
extern int delete_sema();
extern void signal_sema(s32);
extern s32 usb_keyboard_close(s32);
extern s32 usb_mouse_close(s32);

/* Shuts the keyboard and mouse library down: closes every open device, ends the thread, deletes
   the semaphores and clears the slots. Returns 0. */
s32 usb_input_shutdown(void)
{
    s32 i;

    i = 0;
    for (i = 0; i < usb_input_state.max_keyboards; i++) {
        UsbKeyboardSlot *slot = &usb_input_state.keyboards[i];
        if (slot->state == 4)
            usb_keyboard_close(slot->handle);
    }
    i = 0;
    for (i = 0; i < usb_input_state.max_mice; i++) {
        UsbMouseSlot *slot = &usb_input_state.mice[i];
        if (slot->state == 4)
            usb_mouse_close(slot->handle);
    }
    usb_input_state.stop_requested = 1;
    if (usb_input_state.thread_id != 0) {
        suspend_thread(usb_input_state.thread_id);
        signal_sema(usb_input_state.wake_sema);
        terminate_thread(usb_input_state.thread_id);
        delete_thread(usb_input_state.thread_id);
        usb_input_state.thread_id = 0;
    }
    if (usb_input_state.lock_sema != 0) {
        delete_sema(usb_input_state.lock_sema);
        usb_input_state.lock_sema = 0;
    }
    if (usb_input_state.wake_sema != 0) {
        delete_sema(usb_input_state.wake_sema);
        usb_input_state.wake_sema = 0;
    }
    libc_memset(usb_input_state.keyboards, 0, 0x440);
    libc_memset(usb_input_state.mice, 0, 0x1A0);
    usb_input_state.f50 = 0;
    usb_input_state.f54 = 0;
    usb_input_state.started = 0;
    return 0;
}
