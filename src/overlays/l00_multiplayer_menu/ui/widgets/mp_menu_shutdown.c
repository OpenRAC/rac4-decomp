/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 func_L00_0061DE00(s32);
s32 mp_image_buffers_free();
s32 mp_menu_manager_stop();
s32 mp_lobby_detach();
extern s32 D_002209B8;
extern s8 mp_menu_data_loaded;

/* Shuts down the multiplayer menu: clears a flag, frees the image buffers, detaches from the
   lobby and releases the object in D_002209B8. */
s32 mp_menu_shutdown(void) {
    s32 result;
    mp_menu_data_loaded = 0;
    mp_image_buffers_free();
    mp_menu_manager_stop();
    mp_lobby_detach();
    result = func_L00_0061DE00(D_002209B8);
    D_002209B8 = 0;
    return result;
}
