#ifndef PAL_MESSAGE_00420E50_H
#define PAL_MESSAGE_00420E50_H

#include "common.h"

typedef struct {
    u8 pad00[2];
    u8 flags, type, value;
    u8 pad05[7];
    s32 id;
    f32 position[3];
    f32 direction[3];
} Message;

extern s32 D_00220C30;
extern s32 func_0054BD48(u8 *, s32);
extern s32 func_00512370(void *);

#endif
