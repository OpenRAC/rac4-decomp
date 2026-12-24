/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u8 f0[0xC]; u16 fC; u8 fE[2]; } Type1;
extern void *func_0011A518(void *, s32, u32);
extern void *func_01EB66E8(void *arg0);
extern s32 func_01EB62B8(void *, void *, void *);

/* Sends a packet list with a 4 byte word in front and a cleared 16 byte tail behind it; 3 when the send fails. */
s32 func_01EBFB30(s32 arg0, void *arg1, IovList *list, u16 arg3, s32 arg4) {
    Type1 tail;
    IovList l;
    s32 word;
    s32 i;

    word = arg4;
    func_0011A518(&tail, 0, sizeof(tail));
    tail.fC = arg3;
    if (list->count < 8) {
        list->v[list->count].p = &tail;
        list->v[list->count].n = sizeof(tail);
        list->total += sizeof(tail);
        list->count++;
    }
    l.count = 0;
    l.total = 0;
    l.v[l.count].p = &word;
    l.v[l.count].n = 4;
    l.total += 4;
    l.count++;
    for (i = 0; i < list->count; i++) {
        if (l.count < 8) {
            l.v[l.count].p = list->v[i].p;
            l.v[l.count].n = list->v[i].n;
            l.total += list->v[i].n;
            l.count++;
        }
    }
    list->count--;
    list->total -= list->v[list->count].n;
    return func_01EB62B8(arg1, func_01EB66E8(arg1), &l) ? 3 : 0;
}
