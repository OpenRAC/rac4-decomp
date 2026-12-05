#ifndef RAC4_PAL_MENU_TIME_CALLBACKS_H
#define RAC4_PAL_MENU_TIME_CALLBACKS_H

#include "common.h"

typedef struct TimeValue TimeValue;

typedef TimeValue *(*MenuTimeRead)(TimeValue *out);
typedef TimeValue *(*MenuTimeOffset)(TimeValue *out, const TimeValue *value, s32 seconds, s32 nanoseconds);
typedef s32 (*MenuTimeCompare)(const TimeValue *left, const TimeValue *right);
typedef s32 (*MenuTimeParse)(const char *text, s32 length, s32 mode, TimeValue *out);
typedef s32 (*MenuTimeFormat)(TimeValue *value, s32 mode, u8 *out, s32 size);

typedef struct {
    MenuTimeOffset f0;
    MenuTimeCompare f4;
    MenuTimeParse f8;
    MenuTimeFormat fC;
} TimeCallbacks;

extern MenuTimeRead D_004A192C;
extern TimeCallbacks D_004A1948;

TimeValue *func_L00_00520A68(TimeValue *out);
void func_L00_00520FA8(MenuTimeRead callback);
void func_L00_00520FB0(MenuTimeOffset callback);
void func_L00_00521000(MenuTimeCompare callback);
void func_L00_00521050(MenuTimeParse callback);
void func_L00_005215A0(MenuTimeFormat callback);

#endif
