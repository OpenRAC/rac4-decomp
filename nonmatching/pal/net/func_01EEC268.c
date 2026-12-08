/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: SIZE ours 528 / disc 540.
 *
 * Calls 01EEBDBC with its declared no-argument contract and restores the byte-pointer type for 01EEBDD4. See func_01EEC268.md for the follow-up.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_01EEC268 nonmatching/pal/net/func_01EEC268.c --diff
 */
#include "common.h"

#include "network_diagnostic.h"

extern char D_0019B8F0[];
extern s32 func_01EEC260(void *);
extern s32 func_01EEB9CC(s32);
extern void func_01EEB9E8(void *);
extern void func_01EEBB48(void *);
extern s32 func_01EEBC38(s32);
extern void func_01EEBC70(void *);
extern s32 func_01EEBD30(s32);
extern s32 func_01EEBDA0(s32);
extern void func_01EEBDBC(void);
extern void func_01EEBDD4(u8 *);
extern void func_01EEBE54(void *);

/* Dispatch the event and mark receipt of event two. */
s32 func_01EEC268(void *event)
{
    s32 handled = 0;
    switch (func_01EEC260(event)) {
    case 4:
        func_01EEBE54(event);
        break;
    case 8:
        func_01F0C090(D_0019B8F0, 0x662);
        break;
    case 1:
        func_01EEBDA0((s32)event);
        break;
    case 2:
        handled = 1;
        func_01EEBDBC();
        break;
    case 3:
        func_01EEBDD4(event);
        break;
    case 5:
        func_01EEBC70(event);
        break;
    case 6:
        func_01EEBD30((s32)event);
        break;
    case 10:
        func_01EEBB48(event);
        break;
    case 11:
        func_01EEBC38((s32)event);
        break;
    case 12:
        func_01EEB9CC((s32)event);
        break;
    case 13:
        func_01EEB9E8(event);
        break;
    case 0:
        func_01F0C090(D_0019B8F0, 0x65C);
        break;
    case 7:
        func_01F0C090(D_0019B8F0, 0x65F);
        break;
    case 9:
        func_01F0C090(D_0019B8F0, 0x665);
        break;
    case 0x7FFFFFFF:
        func_01F0C090(D_0019B8F0, 0x668);
        break;
    default:
        func_01F0C090(D_0019B8F0, 0x66B);
        break;
    }
    return handled;
}
