#include "common.h"
#include "names/pal/game.h"

/* Accept the value provided by either of the two supported message kinds. */

typedef struct Message {
    char _p0[0x4];
    u16 kind;
    char _p6[0x8 - 0x6];
    s32 value;
} Message;

typedef struct MessageTarget {
    char _p0[0x30];
    s32 value;
} MessageTarget;

s32 ui_label_widget_handle_message(MessageTarget *target, const Message *message) {
    s32 r = 1;

    if (message->kind == 0x6E || message->kind == 0x3E9) {
        target->value = message->value;
    } else {
        r = 0;
    }
    return r;
}
