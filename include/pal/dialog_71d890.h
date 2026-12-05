#ifndef PAL_DIALOG_71D890_H
#define PAL_DIALOG_71D890_H
#include "common.h"
typedef s32 (*PalDialogPredicate)(void);
s32 func_L00_0071DD50(void);
s32 func_L00_0071D890(void *, s32, s32, s32, PalDialogPredicate, s32, f32, s32);
struct Context;
s32 func_L00_0071D9E8(struct Context *, const char *, char *, s32, s32, s32, s32, PalDialogPredicate, u8);
#endif
