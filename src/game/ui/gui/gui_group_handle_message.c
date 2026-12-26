#include "common.h"
#include "names/game.h"

typedef struct GuiGroup GuiGroup;

typedef struct {
    s32 f0;
    u32 flags;
} GuiMessage;

typedef struct {
    u8 pad0[0x20];
    s32 (*handle_message)(GuiGroup *, GuiMessage *);
    s32 (*on_message)(GuiGroup *, GuiMessage *);
} GuiElementVtable;

struct GuiGroup {
    u8 pad0[8];
    GuiElementVtable *vtable;
    u32 flags;
    u8 pad10[0x30];
    GuiGroup *children[106];
    s32 child_count;
};

extern s32 gui_element_handle_message(GuiGroup *, GuiMessage *);

/* Passes a message to a group and, when flagged for broadcast or not consumed, to its handler
   method and its children. Returns whether anything handled it. */
s32 gui_group_handle_message(GuiGroup *group, GuiMessage *message) {
    s32 handled = gui_element_handle_message(group, message);
    s32 i;
    u64 flags;

    if (handled != 0 && !(message->flags & 0x10000)) {
        return handled;
    }
    flags = group->flags;
    if (!((flags >> 1) & 1) && message->f0 == 0) {
        return handled;
    }
    handled = (handled != 0) | (group->vtable->on_message(group, message) != 0);
    if ((message->flags & 0x10000) && message->f0 == 0) {
        for (i = 0; i < group->child_count; i++) {
            handled = (handled != 0) | (group->children[i]->vtable->handle_message(group->children[i], message) != 0);
        }
    }
    return handled;
}
