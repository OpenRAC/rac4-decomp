#include "common.h"
#include "names/game.h"

typedef struct Node Node;

typedef struct {
    s32 f0;
    u32 f4;
} Msg;

typedef struct {
    u8 pad0[0x20];
    s32 (*f20)(Node *, Msg *);
    s32 (*f24)(Node *, Msg *);
} VTable;

struct Node {
    u8 pad0[8];
    VTable *f8;
    u32 fC;
    u8 pad10[0x30];
    Node *children[106];
    s32 f1E8;
};

extern s32 gui_element_handle_message(Node *, Msg *);

/* Passes a message to a group and, when flagged for broadcast or not consumed, to its handler
   method and its children. Returns whether anything handled it. */
s32 gui_group_handle_message(Node *group, Msg *message) {
    s32 handled = gui_element_handle_message(group, message);
    s32 i;
    u64 flags;

    if (handled != 0 && !(message->f4 & 0x10000)) {
        return handled;
    }
    flags = group->fC;
    if (!((flags >> 1) & 1) && message->f0 == 0) {
        return handled;
    }
    handled = (handled != 0) | (group->f8->f24(group, message) != 0);
    if ((message->f4 & 0x10000) && message->f0 == 0) {
        for (i = 0; i < group->f1E8; i++) {
            handled = (handled != 0) | (group->children[i]->f8->f20(group->children[i], message) != 0);
        }
    }
    return handled;
}
