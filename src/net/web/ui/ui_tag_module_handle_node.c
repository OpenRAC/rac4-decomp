/* cflags: @ee296 -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses -fno-strength-reduce */
#include "common.h"
#include "names/net.h"

typedef struct Handler Handler;
typedef struct {
    u8 pad00[0x20];
    void (*dispatch)(Handler *, s32, void *, void *);
} HandlerOps;

struct Handler {
    HandlerOps *ops;
};

typedef struct {
    s32 operation;
    s32 value;
} Action;

/* Default handler of a node: clears both action slots and passes the event on to slot 0x20. */
void ui_tag_module_handle_node(Handler *handler, s32 event, void *source, void *context, Action *actions)
{
    s32 count = 1;

    do {
        --count;
        actions->operation = 0;
        actions->value = 0;
        ++actions;
    } while (count >= 0);
    handler->ops->dispatch(handler, event, source, context);
}
