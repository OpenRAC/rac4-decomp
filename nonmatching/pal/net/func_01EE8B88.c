/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
/*
 * PAL near match. SIZE ours 388 / disc 400.
 *
 * The event switch merges cases 1 and 2 and schedules dispatch and the two initialized stack actions differently.
 * The registered-handler list and callback-written actions remain an interface precondition. Validate the shared session and callback views before landing.
 * 0/6 checked references match at their offsets. 6/6 displaced or regrouped references have a full target in the retail body.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01EE8B88 nonmatching/pal/net/func_01EE8B88.c --diff
 */
#include "common.h"

#include "network_diagnostic.h"

typedef struct {
    u8 pad00[0x6358];
    u8 *eventSource;
} NetworkSession;

typedef struct {
    s32 operation;
    s32 value;
} NetworkAction;

typedef struct NetworkHandler NetworkHandler;
typedef struct {
    u8 pad00[0x18];
    s32 (*accepts)(NetworkHandler *, s32);
    u8 pad1C[8];
    void (*dispatch)(NetworkHandler *, s32, void *, void *, NetworkAction *);
} NetworkHandlerMethods;

struct NetworkHandler {
    const NetworkHandlerMethods *methods;
};

typedef struct {
    u8 pad00[0x14];
    NetworkSession *session;
} DispatchContext;

extern DispatchContext D_001BD330;
extern char D_0019B4E0[];
extern s32 func_01EF2CC4(void);
extern void func_01EE8220(NetworkSession *, s32);
extern void func_01EE955C(NetworkSession *, s32);

/* Dispatch an event through the first registered handler which accepts it. */
void func_01EE8B88(NetworkSession *session, s32 event)
{
    s32 i = 0;
    NetworkHandler **next = (NetworkHandler **)func_01EF2CC4();

    if (*next != NULL) {
        do {
            NetworkHandler *handler = *next++;
            if (handler->methods->accepts(handler, event) != 0) {
                NetworkAction actions[2];
                NetworkAction *action = actions;
                s32 count = 1;

                do {
                    --count;
                    action->operation = 0;
                    action->value = 0;
                    ++action;
                } while (count >= 0);
                D_001BD330.session = session;
                handler->methods->dispatch(handler, event, session->eventSource + 8, &D_001BD330, actions);
                i = 0;
                do {
                    action = &actions[i++];
                    switch (action->operation) {
                    case 1:
                        func_01EE8220(session, action->value);
                        break;
                    case 0:
                        break;
                    case 2:
                        func_01EE8220(session, action->value);
                        break;
                    case 3:
                        func_01EE955C(session, 1);
                        break;
                    default:
                        func_01F0C090(D_0019B4E0, 0x84E);
                        break;
                    }
                } while (i < 2);
                return;
            }
            ++i;
        } while (i < 0x80 && *next != NULL);
    }
}
