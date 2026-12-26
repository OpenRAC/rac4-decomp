#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

void change_thread_priority(s32, s32);
s32 get_thread_id(void);
void func_005662C8(s32);
s32 func_0062A4C8(s32);
void func_0071BE80(s32);
void dnas_shutdown(void);
void music_play_random_in_range(s32, s32, s32);
void func_L00_0062A810(s32, s32, s32);
void mp_screen_close_widgets(void);
extern s32 dnas_signon_state;
extern s32 dnas_saved_thread_priority;

// Run the setup calls for param, `dnas_shutdown` when `dnas_signon_state` is positive,
// and the handle-based calls with `get_thread_id`'s result, then clear `dnas_signon_state`
// and start the func_L00_0062A810 and `music_play_random_in_range` follow-ups.
void mp_signon_screen_exit(s32 param) {
    s32 handle;
    mp_screen_close_widgets();
    func_0071BE80(param);
    if (dnas_signon_state > 0) dnas_shutdown();
    handle = get_thread_id();
    func_005662C8(handle);
    change_thread_priority(handle, dnas_saved_thread_priority);
    dnas_signon_state = 0;
    func_L00_0062A810(func_0062A4C8(1), 0, 0);
    music_play_random_in_range(0, 0, 0x400);
}
