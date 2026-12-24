/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

/* Queue release events for entries absent from the incoming byte list. */
s32 func_00153330(u8 *arg0, u8 *arg1)
{
    s32 n = *(s32 *)(arg0 + 0x100);
    u8 *chars = arg1 + 0x14;
    s32 length = *(s16 *)(arg1 + 0x10);
    s32 i = 0;
    s32 ret = 0;
    if (n > 0) {
        s32 one = 1;
        u8 *ent = arg0 + 0x28;
        u8 *tbl = arg0 + 0x104;
        for (; i < *(s32 *)(arg0 + 0x100); i++, tbl++) {
            u8 c = *tbl;
            s32 found;
            s32 j = 0;

            if (length > 0) {
                do {
                    if (c == chars[j]) {
                        found = 1;
                        goto searched;
                    }
                    j++;
                } while (j < length);
            }
            found = 0;
        searched:
            if (found) {
                continue;
            }
            {
                u8 *hdr = arg0 + 0x24;
                u8 *e;
                s32 idx;
                s32 v;
                s32 event = 2;
                s32 k;
                u8 old;
                u8 m;
                idx = *(u16 *)(hdr + 2);
                k = (c >> 3) + 0xE0;
                old = *(u8 *)(arg0 + k);
                m = one << (c & 7);
                *(u8 *)(arg0 + k) = old & ~m;
                if (*(u16 *)(hdr + 2) >= 10) {
                    ret = 0x8000000D;
                    continue;
                }
                v = *(s32 *)arg1;
                *(s32 *)(ent + (idx << 4)) = v;
                e = hdr + (idx << 4);
                ret = 0;
                *(s16 *)(e + 8) = c;
                *(s16 *)(e + 0xC) = *(u8 *)(arg1 + 0xA);
                *(s16 *)(e + 0xE) = *(u8 *)(arg1 + 0xB);
                *(s16 *)(e + 0x10) = event;
                *(u16 *)(hdr + 2) = *(u16 *)(hdr + 2) + 1;
            }
        }
    }
    return ret;
}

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
    u8 buttons;
    s8 x;
    s8 y;
    s8 wheel;
} MouseEvent;

typedef struct {
    InputDevice device;
    s32 error;
    u8 pad14[8];
    s32 state;
    s32 read;
    s32 write;
    u8 pad28[20];
    u16 count;
    u8 pad3E[2];
    MouseEvent events[5];
} Mouse;

typedef struct {
    u8 client[40];
    s32 reply;
    s32 lock;
    u8 pad30[12];
    s32 closeRequest;
    s32 keyboardCount;
    s32 mouseCount;
    u8 pad48[8];
    s32 keyboardsConnected;
    s32 miceConnected;
    u8 pad58[12];
    s32 keyboardChanged;
    s32 mouseChanged;
    u8 pad6C[4];

    unsigned long interval;
    u8 pad78[16];
    Keyboard keyboards[4];
    Mouse mice[4];
} InputState;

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

extern InputState D_001BCC28;
extern char D_001A4440[];
extern void *func_0011A370(void *, const void *, u32);
extern void func_0011A5D0(char *, char *);
extern s32 func_0011D920(char *, char *, ...);
extern s32 func_00126BC0(s32);
extern s32 func_00126BE0(s32);
extern s32 func_00153448(Keyboard *keyboard, InputReport *report);
extern void func_00153558(Keyboard *keyboard, InputReport *report);

/* Collects the numbers of all held keys in one line of text. */
static __inline__ void list_held_keys(Keyboard *keyboard)
{
    s32 row;
    s32 bit;
    char line[200];
    char text[100];

    line[0] = 0;
    for (row = 0; row < 32; row++) {
        for (bit = 0; bit < 8; bit++) {
            if ((keyboard->held[row] >> bit) & 1) {
                func_0011D920(text, D_001A4440, row * 8 + bit);
                func_0011A5D0(line, text);
            }
        }
    }
}

/* Finds the keyboard of a report and queues its modifier changes, releases and presses. Returns the queue's result or an error. */
s32 func_001536E8(InputReport *report)
{
    s32 index;
    s32 keyCount;
    Keyboard *keyboard;

    for (index = 0; index < D_001BCC28.keyboardCount; index++) {
        if (D_001BCC28.keyboards[index].device.id == report->id) {
            break;
        }
    }
    if (index >= D_001BCC28.keyboardCount) {
        return 0x80000000;
    }
    keyboard = &D_001BCC28.keyboards[index];
    if (report->error != 0) {
        keyboard->error = report->error;
        return report->error;
    }
    /* The first key slot holds 1 when too many keys are down. */
    if (report->data[2] == 1) {
        report->count = 0;
        keyboard->error = 0x8000000C;
        return 0x8000000C;
    }
    func_00126BE0(D_001BCC28.lock);
    func_00153558(keyboard, report);
    keyboard->leds = report->leds;
    keyboard->modifiers = report->modifiers;
    keyCount = 0;
    /* Skip the two header bytes and pack up to six key codes. */
    for (index = 0; index < 6; index++) {
        if (report->data[index + 2] != 0) {
            report->data[keyCount++] = report->data[index + 2];
        }
    }
    report->count = keyCount;
    for (index = 0; index < report->count; index++) {
    }
    keyboard->error = func_00153330(keyboard, report);
    keyboard->error = func_00153448(keyboard, report);
    func_0011A370(keyboard->keys, report->data, report->count);
    keyboard->keyCount = report->count;
    func_00126BC0(D_001BCC28.lock);
    list_held_keys(keyboard);
    return keyboard->error;
}
