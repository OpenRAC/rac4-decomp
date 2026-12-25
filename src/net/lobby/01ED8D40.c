/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01ED8588(s32 arg0);
extern void func_01ED8630(void *, void *, s32);
extern s32 D_00199180[];
extern s32 D_001994A8[];

typedef struct { u32 lo; u32 hi; } Pair;
extern s32 func_01ED8BF0(void *, Pair);

/* Walks the slot bits of cursor through the handler tables until the 0xFFFF end marker; returns -0x15 on a bad step. */
s32 func_01ED8D40(void *cursor, s32 schema, s32 data) {
    s32 *s1;
    s32 id;
    Pair sp;

    if (cursor == NULL) {
        return -0x15;
    }
    if (schema == 0) {
        return -0x15;
    }
    if (data == 0) {
        return -0x15;
    }
    s1 = (s32 *)cursor;
    if (s1[1] != ((s32 (*)(s32))D_001994A8[13])(schema)) {
        return -0x15;
    }
    while ((id = func_01ED8588((s32)cursor)) != 0xFFFF) {
        sp = ((Pair (*)(s32, s32, s32))D_001994A8[3])(schema, id, data);
        if (sp.lo != 0) {
            func_01ED8630(cursor, &sp, 0);
            continue;
        }
        sp = ((Pair (*)(s32, s32, s32))D_00199180[2])(s1[1], id, 0);
        if (func_01ED8BF0(cursor, sp) == 0) {
            return -0x15;
        }
        s1[3] = s1[3] & ~(1 << id);
    }
    return 0;
}
