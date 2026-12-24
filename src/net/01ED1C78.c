/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_0011A518(void *, s32, s32);
extern u16 *func_01ED0BE0(void *, u8);
extern void *func_01ED2458(void *arg0);
extern void func_01ED3B08(void *o);

typedef struct Ent {
    s32 f0;
    void *f4;
    u16 f8;
    u16 fA;
} Ent;

typedef struct Tbl {
    u32 f0;
    u8 pad4[0x10];
    u32 f14;
    u8 pad18[0x30];
    s32 f48;
    s32 f4C;
    u8 pad50[0x3C];
    u16 *f8C;
    Ent *f90;
} Tbl;

typedef struct Msg {
    u16 f0;
    u8 f2;
} Msg;

/* Release the session table entry that matches the message's id and tell the callback which
   slots held it. */
s32 func_01ED1C78(void *s, s32 arg1, s32 arg2, Msg *msg)
{
    Tbl *t;
    u16 *p;
    u32 i;
    u32 j;
    s32 buf[6];

    t = func_01ED2458(s);
    if (t == NULL) {
        return 8;
    }
    p = func_01ED0BE0(s, msg->f2);
    if (p != NULL) {
        for (i = 0; i < t->f14; i++) {
            if (msg->f0 == p[i] || msg->f0 == t->f90[i].f8) {
                p[i] = -2;
                t->f90[i].f8 = -2;
                func_01ED3B08(t->f90[i].f4);
                if (t->f48 != 0) {
                    for (j = 0; j < t->f0; j++) {
                        if (t->f8C[j] == msg->f0) {
                            func_0011A518(buf, 0, 0x18);
                            buf[5] = t->f4C;
                            buf[1] = j;
                            ((void (*)(s32 *))t->f48)(buf);
                            break;
                        }
                    }
                }
                break;
            }
        }
    }
    return 8;
}
