#ifndef RAC4_PAL_MENU_CONTEXT_H
#define RAC4_PAL_MENU_CONTEXT_H

#include "common.h"

typedef struct {
    s32 mode;
    s32 selection;
    s32 displayMode;
    s32 resource;
} MenuContext;

extern s32 D_L00_002228A8;
extern s32 D_L00_002228D8;
extern s32 D_L00_002228E8;

extern s32 D_002218B0__pal;
extern s32 D_002218B8__pal;

extern s32 func_00505B20(void);
extern s32 func_004A1A60(s32 *group, s32 item);

static inline MenuContext *menu_context(s32 slot)
{
    return (MenuContext *)((u32)&D_002218B8__pal + ((u32)slot << 4));
}

#endif
