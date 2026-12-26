#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad00[4];
    u16 kind;
    u8 pad06[2];
    s32 value;
} Message;

typedef struct {
    u8 pad00[0x30];
    s32 value;
} Object;

/* Keeps the value of a message of kind 0x6E or 0x3E9; returns 1 for those kinds, 0 for any other. */
s32 ui_label_widget_handle_message(Object *object, Message *message) {
    s32 taken = 1;

    if (message->kind == 0x6E || message->kind == 0x3E9) {
        object->value = message->value;
    } else {
        taken = 0;
    }
    return taken;
}
