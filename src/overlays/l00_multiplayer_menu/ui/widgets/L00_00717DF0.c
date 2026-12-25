#include "common.h"
#include "names/level_00.h"

void func_L00_00717C68();
void func_L00_00717E48(s32);
void func_L00_00717EC8();
extern s32 mp_preview_model_classes;

/* Changes the class of a preview slot and reloads the models. */
void func_L00_00717DF0(s32 model_class, s32 slot) {
    func_L00_00717E48(slot);
    *(s32 *)((slot * 4) + (u8 *)&mp_preview_model_classes) = model_class;
    func_L00_00717C68();
    func_L00_00717EC8();
}
