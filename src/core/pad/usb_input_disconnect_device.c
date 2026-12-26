/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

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
    u8 fC8[16];
    u8 padD8[8];
    u8 held[32];
    s32 keyCount;
    u8 keys[4];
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
    MouseEvent events[4];
} Mouse;

/* A keyboard's last bytes share the row with the head of the next one. */
typedef struct {
    u8 pad0[8];
    Keyboard keyboard;
} KeyboardSlot;

typedef struct {
    u8 pad0[8];
    Mouse mouse;
} MouseSlot;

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
    u8 pad78[8];
    KeyboardSlot keyboards[4];
    MouseSlot mice[4];
} InputState;

extern InputState usb_input_state_full;
extern void signal_sema(s32);

/* Gives the input state free again. */
static __inline__ void unlock(void) {
    signal_sema(usb_input_state_full.lock);
}

extern s32 wait_sema(s32);
extern void *libc_memset(void *, s32, u32);

/* Marks the keyboard or mouse with this id as disconnected, unless it already is. */
void usb_input_disconnect_device(s32 id) {
    s32 i;
    Keyboard *k;

    for (i = 0; i < usb_input_state_full.keyboardCount; i++) {
        if (usb_input_state_full.keyboards[i].keyboard.device.id == id) {
            if ((usb_input_state_full.keyboards + i)->keyboard.state == 6) {
                return;
            }
            wait_sema(usb_input_state_full.lock);
            k = &usb_input_state_full.keyboards[i].keyboard;
            (usb_input_state_full.keyboards + i)->keyboard.error = 0x80000006;
            (usb_input_state_full.keyboards + i)->keyboard.state = 6;
            (usb_input_state_full.keyboards + i)->keyboard.device.id = -1;
            usb_input_state_full.keyboardChanged = 1;
            libc_memset(k->fC8, 0, sizeof(k->fC8));
            libc_memset(k->queue.events, 0, sizeof(k->queue.events));
            (usb_input_state_full.keyboards + i)->keyboard.queue.count = 0;
            (usb_input_state_full.keyboards + i)->keyboard.queue.start = 0;
            unlock();
            return;
        }
    }

    for (i = 0; i < usb_input_state_full.mouseCount; i++) {
        if ((usb_input_state_full.mice + i)->mouse.device.id == id) {
            if ((usb_input_state_full.mice + i)->mouse.state == 6) {
                return;
            }
            wait_sema(usb_input_state_full.lock);
            (usb_input_state_full.mice + i)->mouse.error = 0x80000006;
            (usb_input_state_full.mice + i)->mouse.state = 6;
            (usb_input_state_full.mice + i)->mouse.device.id = -1;
            usb_input_state_full.mouseChanged = 1;
            unlock();
            return;
        }
    }
}
