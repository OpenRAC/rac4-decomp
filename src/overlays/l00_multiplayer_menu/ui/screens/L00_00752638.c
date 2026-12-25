#include "common.h"
#include "names/level_00.h"

void func_0071BE80(s32);
void func_L00_00717C68(void);
void func_L00_0071B478(void *);
extern s32 mp_preview_skin;

/* Closes the profile editor: clears the preview skin, runs the common page shutdown and releases
   the preview models. */
void func_L00_00752638(s32 screen) {
    mp_preview_skin = -1;
    func_L00_0071B478((void *)screen);
    func_0071BE80(screen);
    func_L00_00717C68();
}
