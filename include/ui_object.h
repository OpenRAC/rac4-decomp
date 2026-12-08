#ifndef RAC4_UI_OBJECT_H
#define RAC4_UI_OBJECT_H

#include "common.h"

s32 func_005040B0(u32 key);
s32 func_00506B70(u32 key);
s32 func_00504D68(s32 handle, u32 mask, u32 value);
s32 func_00504E68(s32 handle, s32 a, s32 b);
u8 *func_00502A88(u8 *data, s32 base, s32 parent, u32 flags);
u8 *func_005031D0(u8 *data, s32 base, s32 parent, u32 flags);

typedef s32 UiObjectFlagCallback(void *object, u32 mask, u32 value);
typedef s32 UiObjectIntegerCallback(void *object, s32 a, s32 b);

/* Store heterogeneous callbacks by address and restore their type before dispatch. */
typedef void (*UiStoredCallback)(void);

typedef struct {
    u32 key;
    UiStoredCallback value;
} UiCallbackEntry;

typedef struct {
    s32 pad;
    s32 count;
    UiCallbackEntry entries[8];
} UiCallbackTable;

extern UiCallbackTable D_003364B8;
extern UiCallbackTable D_00336548;

UiStoredCallback func_00507CD0(void *table, u32 key);
s32 func_00508D00(UiCallbackTable *table, u32 key, UiStoredCallback callback);

UiObjectFlagCallback func_00508C90;
UiObjectFlagCallback func_005097C0;
UiObjectFlagCallback func_0050A180;
UiObjectFlagCallback func_0050A870;
UiObjectFlagCallback func_0050AEF0;
UiObjectFlagCallback func_0050B4A0;
UiObjectFlagCallback func_0050BB10;

UiObjectIntegerCallback func_00508EE8;
UiObjectIntegerCallback func_00509898;
UiObjectIntegerCallback func_0050A258;
UiObjectIntegerCallback func_0050A948;
UiObjectIntegerCallback func_0050AFC8;
UiObjectIntegerCallback func_0050B578;
UiObjectIntegerCallback func_0050BBE8;

#endif
