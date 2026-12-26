#include "common.h"

// For messages 0x6E and 0x3E9, store their +0x8 at +0x30 and return 1; else return 0.

typedef struct GuiMessage {
    char _p0[0x4];
    u16 message_id;
    char _p6[0x8 - 0x6];
    s32 value;
} GuiMessage;

typedef struct GuiValueElement {
    char _p0[0x30];
    s32 value;
} GuiValueElement;

/* Handles messages 0x6E and 0x3E9 by storing the message value at offset 0x30 of the object and
   returning 1; returns 0 for any other message. */
s32 func_L00_006A6938(GuiValueElement *object, GuiMessage *message) {
    s32 r = 1;

    if (message->message_id == 0x6E || message->message_id == 0x3E9) {
        object->value = message->value;
    } else {
        r = 0;
    }
    return r;
}
