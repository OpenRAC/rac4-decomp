#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern int change_thread_priority();
extern s32 get_thread_id(void);
extern void usb_input_thread_suspend();
extern s32 usb_keyboard_close(s32);
extern s32 mp_saved_thread_priority;
extern s32 online_session_state_short[];

/* Releases the menu resource, resets its slot and re-queries the config. */
void mp_keyboard_polling_stop(void) {
    usb_keyboard_close(online_session_state_short[10]);
    online_session_state_short[10] = -1;
    usb_input_thread_suspend();
    change_thread_priority(get_thread_id(), mp_saved_thread_priority);
}
