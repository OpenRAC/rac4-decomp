/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef void (*Handler)(void **, void *, s32);

extern void func_01EBE4D8(void *, void *);
extern void func_01EB9360(void *, void *);
extern void func_01EB94B0(void *, void *);
extern void func_01EB9578(void *, s32, s32);
extern s32 func_01EB96C0(s32, s32, s32);
extern s32 func_01EB96E0(s32, s32, s32);
extern s32 func_01EB9700(s32, s32, s32);

/* Picks the handler for the message kind and calls it on the session when it belongs to arg0. */
void func_01EB8EF8__pal(void *arg0, void *arg1, u32 kind, s32 arg3, void **session)
{
    Handler fn = NULL;

    if (*session != arg0) {
        func_01EBE4D8(arg0, arg1);
        if (*session != arg0) {
            return;
        }
    }
    switch (kind) {
    case 0:
        fn = (Handler)func_01EB9360;
        break;
    case 1:
        fn = (Handler)func_01EB94B0;
        break;
    case 2:
        fn = (Handler)func_01EB9578;
        break;
    case 4:
        fn = (Handler)func_01EB96C0;
        break;
    case 3:
        fn = (Handler)func_01EB96E0;
        break;
    case 5:
        fn = (Handler)func_01EB9700;
        break;
    }
    if (fn != NULL) {
        fn(session, arg1, arg3);
    }
}
