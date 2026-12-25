#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_L00_005BCBF0(void *, void *, s32);
extern void func_L00_007099A0(s32 arg0);
extern s32 func_L00_007099F0(void);
extern void *mp_message_type_get(u32 arg0);
extern void func_L00_0070A1C0(void);
extern void func_007099C8(s32 arg0);
extern void *func_00709A20();
extern u8 *mp_session;

void *D_00220A0C = 0;
void *D_00220A18 = 0;
void *D_00220A1C = 0;
u8 D_00220A03 = 0;
u8 D_00220A20 = 0;
u8 D_00220A21 = 0;
s32 mp_message_queue_head = 0;

/* Drains the pending-object list, then on request 9 hands the first entry to its handler; returns 1 when the request was taken. */
s32 func_L00_00709E20(s32 arg0) {
    u8 buf[0x1A0];
    u8 *owner;
    void *obj;
    void *node;
    void *head;
    void *tail;
    void *entry;
    void *handler;
    s32 stop;
    s32 r;
    s32 res;
    s32 ret;

    ret = 0;
    owner = *(u8 **)(mp_session + 0x64);
    if (D_00220A03 == 0) {
        D_00220A03 = 1;
        if (owner[0x11E] != 0) {
            head = 0;
            if (D_00220A20 != 0) {
                tail = 0;
                stop = 0;
                do {
                    node = func_00709A20();
                    if (node != 0) {
                        obj = mp_message_type_get(*(u32 *)node);
                        if (obj != 0) {
                            r = ((s32 (*)(s32, void *, void *))*(void **)((u8 *)obj + 8))(2, node, *(void **)((u8 *)obj + 0xC));
                            if (r != 2) {
                                D_00220A0C = *(void **)((u8 *)D_00220A0C + 0x19C);
                                *(void **)((u8 *)node + 0x19C) = 0;
                                if (r == 1) {
                                    if (tail != 0) {
                                        *(void **)((u8 *)tail + 0x19C) = node;
                                    }
                                    tail = node;
                                    if (head == 0) {
                                        head = tail;
                                    }
                                } else if (r == 0) {
                                    func_L00_007099A0((s32)node);
                                }
                            }
                        }
                        if (D_00220A20 == 0) {
                            stop = 1;
                            *(void **)((u8 *)tail + 0x19C) = D_00220A18;
                            tail = D_00220A1C;
                        }
                    } else {
                        stop = 1;
                    }
                } while (stop == 0);
                D_00220A18 = head;
                D_00220A1C = tail;
            }
            func_L00_0070A1C0();
            if (arg0 == 9 && D_00220A21 != 0 && mp_message_queue_head != 0) {
                entry = (void *)func_L00_007099F0();
                handler = mp_message_type_get(*(u32 *)entry);
                if (handler != 0) {
                    func_L00_005BCBF0(buf, entry, 0x1A0);
                    res = ((s32 (*)(s32, void *, void *))*(void **)((u8 *)handler + 8))(1, buf, *(void **)((u8 *)handler + 0xC));
                    if (res != 2) {
                        D_00220A0C = *(void **)((u8 *)D_00220A0C + 0x19C);
                        if (res == 1) {
                            func_007099C8((s32)entry);
                        } else if (res == 0) {
                            func_L00_007099A0((s32)entry);
                        }
                    }
                }
                ret = 1;
            }
        }
        D_00220A03 = 0;
    }
    return ret;
}
