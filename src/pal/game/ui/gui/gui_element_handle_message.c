#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Object Object;
typedef struct {
    s32 enabled;
    u16 kind;
    u16 unused;
    u32 mask;
} Event;
typedef struct {
    u32 id;
    u16 kind;
    u8 data[6];
} Action;
typedef struct {
    u32 unused;
    u16 kind;
    u16 unused06;
    u32 mask;
    Action actions[15];
} Handler;
typedef struct {
    void *unused[9];
    s32 (*fallback)(Object *, const Event *);
} VTable;
struct Object {
    u32 unused00, unused04;
    VTable *vtable;
    u32 flags;
    u8 pad10[0x2C];
    const Handler **handlers;
};
typedef struct {
    s32 unused;
    void *context;
} Manager;

extern Manager gui_manager[];
extern Manager *gui_manager_init(void);
extern s32 gui_element_handle_flag_message(Object *, const Event *);
extern void *gui_manager_event_queue(Manager *);
extern s32 gui_event_queue_push_pal(void *, const Action *);

static inline Manager *getManager(void)
{
    if (gui_manager[0].context)
        return gui_manager;
    return gui_manager_init();
}

/* Handles an input or command message for an element: applies the built-in flag messages, then
   queues the actions of every bound handler that matches. Calls the element's fallback method
   when nothing matched. Returns whether it was handled. */
s32 gui_element_handle_message(Object *element, const Event *message)
{
    s32 handled = 0;
    u32 index;
    s32 action, matches;
    const Handler *handler;

    if (!(element->flags & 2) && !message->enabled)
        goto done;
    handled = gui_element_handle_flag_message(element, message);
    if (element->handlers) {
        for (index = 0; *(const Handler **)((u32)element->handlers + (index << 2)); index++) {
            handler = *(const Handler **)((u32)element->handlers + (index << 2));
            matches = 0;
            if (message->kind == 1) {
                if (handler->kind == 1 && (message->mask & handler->mask))
                    matches = 1;
            } else if (handler->kind == message->kind) {
                matches = 1;
            }
            if (matches) {
                handled = 1;
                for (action = 0;
                     action < 15 && handler->actions[action].kind;
                     action++) {
                    gui_event_queue_push_pal(gui_manager_event_queue(getManager()),
                                  &handler->actions[action]);
                }
            }
        }
    }
    if (!handled)
        element->vtable->fallback(element, message);
done:
    return handled;
}
