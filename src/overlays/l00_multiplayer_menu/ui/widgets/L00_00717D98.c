#include "common.h"
#include "names/level_00.h"

extern s32 mp_preview_model_classes;
extern s32 mp_preview_model_count;
extern void func_L00_00717C68(void);
extern void func_L00_00717E48();
extern void func_L00_00717EC8();

// Clears a slot and decrements the count.
void func_L00_00717D98(s32 arg0) {
    func_L00_00717E48(arg0);
    func_L00_00717C68();
    *(s32 *)((arg0 * 4) + (u8 *)&mp_preview_model_classes) = -1;
    mp_preview_model_count = mp_preview_model_count - 1;
    func_L00_00717EC8(-1);
}
