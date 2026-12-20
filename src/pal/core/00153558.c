/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_001901A8. */
#include "common.h"

typedef struct {
    u8 reserved[2];
    s16 type;
    s16 id;
    u8 pad06[8];
    u16 flags;
} InputDevice;

typedef struct {
    u32 time;
    u16 key;
    u16 reserved;
    u16 leds;
    u16 modifiers;
    u16 action;
    u16 pad0E;
} KeyEvent;

typedef struct {
    u16 start;
    u16 count;
    KeyEvent events[10];
} KeyQueue;

typedef struct {
    InputDevice device;
    s32 error;
    u8 pad14[8];
    s32 state;
    u8 leds;
    u8 modifiers;
    u8 pad22[2];
    KeyQueue queue;
    u8 padC8[24];
    u8 held[32];
    s32 keyCount;
    u8 keys[8];
    u8 pad10C[4];
} Keyboard;

typedef struct {
    u32 time;
    s16 type;
    s16 id;
    u16 pad08;
    u8 leds;
    u8 modifiers;
    s32 error;
    u32 count;
    u8 data[8];
} InputReport;

static __inline__ void updateKey(Keyboard *keyboard, u8 key, s32 action)
{
    s32 index = key >> 3;
    u8 mask = 1 << (key & 7);
    u8 bits = keyboard->held[index];

    switch (action) {
    case 1:
    case 3:
        bits |= mask;
        break;
    case 2:
        bits &= ~mask;
        break;
    }
    keyboard->held[index] = bits;
}

static __inline__ s32 queueKey(Keyboard *keyboard, InputReport *report, u8 key, s32 action)
{
    KeyQueue *queue = &keyboard->queue;
    s32 index = queue->count;

    updateKey(keyboard, key, action);
    if (queue->count >= 10) {
        return 0x8000000D;
    }
    queue->events[index].time = report->time;
    queue->events[index].key = key;
    queue->events[index].leds = report->leds;
    queue->events[index].modifiers = report->modifiers;
    queue->events[index].action = action;
    queue->count++;
    return 0;
}

extern u8 D_0016F978[8];

void func_00153558(Keyboard *keyboard, InputReport *report) {
    u8 previous = keyboard->modifiers;
    u8 modifiers = report->modifiers;
    u8 changed = previous ^ modifiers;
    s32 i;

    for (i = 0; i < 8; i++) {
        u8 mask = 1 << i;

        if (changed & mask) {
            u8 key = D_0016F978[i];
            s32 action = (modifiers & mask) ? 1 : 2;

            queueKey(keyboard, report, key, action);

            updateKey(keyboard, key, action);
        }
    }
}
