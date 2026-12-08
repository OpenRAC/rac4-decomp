/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
/*
 * PAL near match. SIZE ours 544 / disc 572.
 *
 * The nested action switch shares the report blocks differently from the PAL code.
 * The initialized widget, controller and target paths must satisfy the retail diagnostic preconditions. Reconcile the local state view with the C owner of 01EEF814.
 * 11/17 checked references match at their offsets. 6/6 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EF6F04 nonmatching/pal/net/func_01EF6F04.c --diff
 */
#include "common.h"

#include "network_diagnostic.h"

typedef struct InputController InputController;
typedef struct {
    u8 pad00[0xC];
    s32 (*test)(InputController *, s32, u16);
} InputMethods;
struct InputController {
    u8 pad00[0xD8];
    const InputMethods *methods;
};

typedef struct {
    u8 pad00[4];
    InputController *input;
} InputContext;

typedef struct {
    s32 initialized;
    u8 pad04[0x7C];
    InputContext *context;
    u8 pad84[0x30];
    s32 button;
    char *text;
    s32 fBC;
} InputWidget;

typedef struct {
    u8 pad00[0x24];
    s32 active;
} NetworkWidgetState;

typedef struct {
    u8 pad00[0x5B10];
    s32 active;
} InputTarget;

typedef struct NoticeSink NoticeSink;
typedef struct {
    u8 pad00[0xC];
    void (*send)(NoticeSink *, s32, const char *);
} NoticeMethods;
struct NoticeSink {
    const NoticeMethods *methods;
};

extern char D_0019CD58[];
extern const char D_0019CD70[];
extern s32 func_01EEE12C(void);
extern s32 func_01EEE39C(void);
extern void func_01EEF814(NetworkWidgetState *, s32, s32);
extern u32 func_0011AB04(const char *);
extern void func_01EE68FC(InputTarget *, char *, s32);

/* Process the widget's configured button and submit its pending text. */
s32 func_01EF6F04(InputWidget *widget, InputTarget *target)
{
    InputController *input = widget->context->input;
    NetworkWidgetState *state = (NetworkWidgetState *)func_01EEE12C();
    s32 slot;

    if (widget->initialized == 0)
        func_01F0C090(D_0019CD58, 0x7B);
    if (input == NULL)
        func_01F0C090(D_0019CD58, 0x7C);
    if (target == NULL)
        func_01F0C090(D_0019CD58, 0x7D);
    if (widget->button == -1)
        func_01F0C090(D_0019CD58, 0x82);
    if (widget->text == NULL)
        func_01F0C090(D_0019CD58, 0x88);

    if (state->active == 0) {
        if (input->methods->test(input, 0x11, widget->button) == 0)
            return 1;
        switch (widget->button) {
        case 0x10: slot = 1; goto report;
        case 0x40: slot = 0; goto report;
        case 0x80: slot = 2; goto report;
        case 0x20: slot = 3; goto report;
        case 0x4: slot = 6; goto report;
        case 0x1: slot = 7; goto report;
        case 0x8: slot = 4;
        report:
            func_01EEF814(state, slot, (s32)widget);
            break;
        case 0x2:
            func_01EEF814(state, 5, (s32)widget);
            break;
        }
        if (target->active == 0) {
            if (func_0011AB04(widget->text) != 0) {
                NoticeSink *sink;
                func_01EE68FC(target, widget->text, widget->fBC);
                sink = (NoticeSink *)func_01EEE39C();
                sink->methods->send(sink, 1, D_0019CD70);
            }
            return 0;
        }
    }
    return 1;
}
