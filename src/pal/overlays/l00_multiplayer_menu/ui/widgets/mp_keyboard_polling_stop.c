#include "pal/profile_001721E0.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 mp_saved_thread_priority;
extern s32 usb_keyboard_close(s32);
extern s32 usb_input_thread_suspend(void);
extern s32 get_thread_id(void);
extern s32 change_thread_priority(s32, s32);
void mp_keyboard_polling_stop(void)
{
    usb_keyboard_close(online_session_state_pal.region20.words.f28);
    online_session_state_pal.region20.words.f28 = -1;
    usb_input_thread_suspend();
    change_thread_priority(get_thread_id(), mp_saved_thread_priority);
}
