#ifndef PAL_CONTEXT_ENTRIES_H
#define PAL_CONTEXT_ENTRIES_H

#include "common.h"

typedef struct {
    void (*init)(void);
    void (*enable)(s32 context);
    void (*disable)(s32 context);
} ContextEntry;

extern u8 D_00306E20[];
extern ContextEntry D_003D8E40[];

#endif
