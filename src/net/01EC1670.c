/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; s32 n; } Iov;
typedef struct { Iov v[8]; s32 total; s32 count; } IovList;
typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; u16 f8; u16 fA; s32 fC; } Type1;
typedef struct Type2 { s32 f0; struct Type2 *f4; u8 f8[1]; } Type2;
extern void *func_01EB62B8(void *, s32, void *);
extern void *func_01EB6408(void *arg0, void *arg1);
extern void *func_01EB66E8(void *arg0);
extern u16 func_01EBD5C8(u8 *a0);
extern s32 func_01EC1DB8(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_01EC1DF8(void *, void *, s32 *);

/* Builds the {pointer, length} list for packet arg1 and queues it on arg2's send list, in sequence order */
s32 func_01EC1670(s32 arg0, u8 *arg1, u8 *arg2, s32 arg3) {
    IovList l;
    Type1 h;
    s32 err;
    s32 ret;
    Type2 *node;
    Type2 *prev;
    s32 done;
    u16 seq;
    u8 *e;
    void *r;
    s32 d;

    prev = NULL;
    done = 0;
    h.fC = arg3;
    ((u8 *)&h.f2)[0] = arg1[0];
    ((u8 *)&h.f2)[1] = arg1[1];
    ((u8 *)&h.f0)[0] = arg1[0];
    ((u8 *)&h.f0)[1] = arg1[1];
    h.f2 &= 0xF800;
    err = 0;
    h.f0 &= 0x7FF;
    if (h.f2 & 0x6000) {
        h.f4 = 4;
    } else {
        h.f4 = 2;
    }
    l.count = 0;
    l.total = 0;
    l.v[l.count].p = &h.fC;
    l.v[l.count].n = 4;
    l.total += 4;
    l.count++;
    if (l.count < 8) {
        l.v[l.count].p = arg1;
        l.v[l.count].n = h.f4 + h.f0;
        l.total += h.f4 + h.f0;
        l.count++;
    }
    ret = func_01EC1DF8(arg2, arg1, &err);
    ((u8 *)&h.f6)[0] = arg1[0];
    ((u8 *)&h.f6)[1] = arg1[1];
    h.f6 &= 0xF800;
    if (err == 0) {
        if (h.f6 & 0x4000) {
            node = NULL;
            seq = func_01EBD5C8(arg1);
            if (arg2 + 0x24 != NULL) {
                node = *(Type2 **)(arg2 + 0x30);
            }
            for (; node != NULL; node = node->f4) {
                if (node->f0 == 0) {
                    continue;
                }
                e = node ? node->f8 : NULL;
                ((u8 *)&h.f8)[0] = e[0];
                ((u8 *)&h.f8)[1] = e[1];
                h.f8 &= 0xF800;
                d = func_01EBD5C8(e) - seq;
                if (!(h.f8 & 0x4000)) {
                    continue;
                }
                if ((s16)d > 0) {
                    if (prev != NULL) {
                        if ((u32)(*(s32 *)(arg2 + 0x24) - *(s32 *)(arg2 + 0x28)) < 0x5AB) {
                            goto out;
                        }
                        r = func_01EB62B8(arg2 + 0x24, (s32)prev, &l);
                        if (r != 0) {
                            return (s32)r;
                        }
                    } else {
                        if (seq != *(u16 *)(arg2 + 0x68) + 1 &&
                            (u32)(*(s32 *)(arg2 + 0x24) - *(s32 *)(arg2 + 0x28)) < 0x5AB) {
                            goto out;
                        }
                        r = func_01EB6408(arg2 + 0x24, &l);
                        if (r != 0) {
                            return (s32)r;
                        }
                    }
                    done = 1;
                    break;
                }
                prev = node;
            }
            if (done == 0) {
                if ((u32)(*(s32 *)(arg2 + 0x24) - *(s32 *)(arg2 + 0x28)) < 0x5AB) {
                    goto out;
                }
                r = func_01EB62B8(arg2 + 0x24, (s32)func_01EB66E8(arg2 + 0x24), &l);
                if (r != 0) {
                    return (s32)r;
                }
            }
            ret = func_01EC1DB8(arg0, (s32)arg2, (s32)arg1);
        } else {
            if ((u32)(*(s32 *)(arg2 + 0x24) - *(s32 *)(arg2 + 0x28)) < 0x5AB) {
                goto out;
            }
            if (h.f6 & 0x2000) {
                *(u16 *)(arg2 + 0x66) = func_01EBD5C8(arg1);
                if (*(u16 *)(arg2 + 0x66) == 0xFFFF) {
                    *(u16 *)(arg2 + 0x66) = 0;
                }
            }
            r = func_01EB62B8(arg2 + 0x24, (s32)func_01EB66E8(arg2 + 0x24), &l);
            if (r != 0) {
                return (s32)r;
            }
        }
    } else if (h.f6 & 0x4000) {
        ret = func_01EC1DB8(arg0, (s32)arg2, (s32)arg1);
    }
out:
    return ret;
}
