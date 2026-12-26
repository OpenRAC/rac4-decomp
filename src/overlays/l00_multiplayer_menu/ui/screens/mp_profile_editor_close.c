#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

void func_0071BE80(s32);
void mp_preview_models_release(void);
void mp_screen_close_widgets(void *);
extern s32 mp_preview_skin;

/* Closes the profile editor: clears the preview skin, runs the common page shutdown and releases
   the preview models. */
void mp_profile_editor_close(s32 screen) {
    mp_preview_skin = -1;
    mp_screen_close_widgets((void *)screen);
    func_0071BE80(screen);
    mp_preview_models_release();
}
