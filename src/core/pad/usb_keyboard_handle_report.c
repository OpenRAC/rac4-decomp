/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Queues a release event (action 2) and clears the held bit for each key that was held but is
   not in the new report. Returns 0, or 0x8000000D when the 10-entry queue is full. */
s32 usb_keyboard_queue_releases(u8 *keyboard, u8 *report)
{
    s32 held_count = *(s32 *)(keyboard + 0x100);
    u8 *report_keys = report + 0x14;
    s32 report_count = *(s16 *)(report + 0x10);
    s32 i = 0;
    s32 status = 0;
    if (held_count > 0) {
        s32 one = 1;
        u8 *events = keyboard + 0x28;
        u8 *held_keys = keyboard + 0x104;
        for (; i < *(s32 *)(keyboard + 0x100); i++, held_keys++) {
            u8 key = *held_keys;
            s32 found;
            s32 j = 0;

            if (report_count > 0) {
                do {
                    if (key == report_keys[j]) {
                        found = 1;
                        goto searched;
                    }
                    j++;
                } while (j < report_count);
            }
            found = 0;
        searched:
            if (found) {
                continue;
            }
            {
                u8 *queue = keyboard + 0x24;
                u8 *e;
                s32 slot;
                s32 v;
                s32 event = 2;
                s32 k;
                u8 held_bits;
                u8 mask;
                slot = *(u16 *)(queue + 2);
                k = (key >> 3) + 0xE0;
                held_bits = *(u8 *)(keyboard + k);
                mask = one << (key & 7);
                *(u8 *)(keyboard + k) = held_bits & ~mask;
                if (*(u16 *)(queue + 2) >= 10) {
                    status = 0x8000000D;
                    continue;
                }
                v = *(s32 *)report;
                *(s32 *)(events + (slot << 4)) = v;
                e = queue + (slot << 4);
                status = 0;
                *(s16 *)(e + 8) = key;
                *(s16 *)(e + 0xC) = *(u8 *)(report + 0xA);
                *(s16 *)(e + 0xE) = *(u8 *)(report + 0xB);
                *(s16 *)(e + 0x10) = event;
                *(u16 *)(queue + 2) = *(u16 *)(queue + 2) + 1;
            }
        }
    }
    return status;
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

extern InputState usb_input_state_full;
extern char usb_keyboard_key_number_format[];
extern void *libc_memcpy(void *, const void *, u32);
extern void libc_strcat(char *, char *);
extern s32 libc_sprintf(char *, char *, ...);
extern s32 signal_sema(s32);
extern s32 wait_sema(s32);
extern s32 usb_keyboard_queue_presses(Keyboard *keyboard, InputReport *report);
extern void usb_keyboard_queue_modifiers(Keyboard *keyboard, InputReport *report);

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
                libc_sprintf(text, usb_keyboard_key_number_format, row * 8 + bit);
                libc_strcat(line, text);
            }
        }
    }
}

/* Handles one keyboard report: queues modifier, release and press events and records the keys
   now held. Returns 0 or an error code (0x8000000C when too many keys are down). */
s32 usb_keyboard_handle_report(InputReport *report)
{
    s32 index;
    s32 keyCount;
    Keyboard *keyboard;

    for (index = 0; index < usb_input_state_full.keyboardCount; index++) {
        if (usb_input_state_full.keyboards[index].device.id == report->id) {
            break;
        }
    }
    if (index >= usb_input_state_full.keyboardCount) {
        return 0x80000000;
    }
    keyboard = &usb_input_state_full.keyboards[index];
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
    wait_sema(usb_input_state_full.lock);
    usb_keyboard_queue_modifiers(keyboard, report);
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
    keyboard->error = usb_keyboard_queue_releases(keyboard, report);
    keyboard->error = usb_keyboard_queue_presses(keyboard, report);
    libc_memcpy(keyboard->keys, report->data, report->count);
    keyboard->keyCount = report->count;
    signal_sema(usb_input_state_full.lock);
    list_held_keys(keyboard);
    return keyboard->error;
}
