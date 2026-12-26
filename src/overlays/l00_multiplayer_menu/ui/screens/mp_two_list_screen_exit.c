/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern s32 mp_preview_skin;
void mp_preview_models_release();                        /* extern */
s32 mp_screen_close_widgets();                        /* extern */
s32 mp_screen_pop_layer(void *);                  /* extern */
s32 mp_screen_close_frame(void *);                  /* extern */

/* Screen exit step: closes the widgets and the frame, forgets the last chosen value (-1), clears
   the two output pointers and the controller word, and releases the preview models. */
void mp_two_list_screen_exit(void *menu) {
    mp_screen_close_widgets();
    mp_screen_close_frame(menu);
    mp_screen_pop_layer(menu);
    mp_preview_skin = -1;
    (*(s32 *)((u8 *)(menu) + 0x264)) = 0;
    (*(s32 *)((u8 *)(menu) + 0x268)) = 0;
    (*(s32 *)((u8 *)(menu) + 0x260)) = 0;
    mp_preview_models_release();
}
