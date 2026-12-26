#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_L00_005BCBF0(void *, void *, s32);
extern void mp_message_queue_append(s32 arg0);
extern s32 mp_message_queue_pop(void);
extern void *mp_message_type_get(u32 arg0);
extern void mp_unread_message_blink_update(void);
extern void func_007099C8(s32 arg0);
extern void *func_00709A20();
extern u8 *mp_session;

void *mp_message_free_list = 0;
void *mp_message_deferred_head = 0;
void *mp_message_deferred_tail = 0;
u8 mp_message_queue_busy = 0;
u8 mp_message_deferred_dispatch_enabled = 0;
u8 mp_message_prompt_dispatch_enabled = 0;
s32 mp_message_queue_head = 0;

/* Drains the pending-object list, then on request 9 hands the first entry to its handler; returns 1 when the request was taken. */
s32 mp_message_process_pending(s32 arg0) {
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
    if (mp_message_queue_busy == 0) {
        mp_message_queue_busy = 1;
        if (owner[0x11E] != 0) {
            head = 0;
            if (mp_message_deferred_dispatch_enabled != 0) {
                tail = 0;
                stop = 0;
                do {
                    node = func_00709A20();
                    if (node != 0) {
                        obj = mp_message_type_get(*(u32 *)node);
                        if (obj != 0) {
                            r = ((s32 (*)(s32, void *, void *))*(void **)((u8 *)obj + 8))(2, node, *(void **)((u8 *)obj + 0xC));
                            if (r != 2) {
                                mp_message_free_list = *(void **)((u8 *)mp_message_free_list + 0x19C);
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
                                    mp_message_queue_append((s32)node);
                                }
                            }
                        }
                        if (mp_message_deferred_dispatch_enabled == 0) {
                            stop = 1;
                            *(void **)((u8 *)tail + 0x19C) = mp_message_deferred_head;
                            tail = mp_message_deferred_tail;
                        }
                    } else {
                        stop = 1;
                    }
                } while (stop == 0);
                mp_message_deferred_head = head;
                mp_message_deferred_tail = tail;
            }
            mp_unread_message_blink_update();
            if (arg0 == 9 && mp_message_prompt_dispatch_enabled != 0 && mp_message_queue_head != 0) {
                entry = (void *)mp_message_queue_pop();
                handler = mp_message_type_get(*(u32 *)entry);
                if (handler != 0) {
                    func_L00_005BCBF0(buf, entry, 0x1A0);
                    res = ((s32 (*)(s32, void *, void *))*(void **)((u8 *)handler + 8))(1, buf, *(void **)((u8 *)handler + 0xC));
                    if (res != 2) {
                        mp_message_free_list = *(void **)((u8 *)mp_message_free_list + 0x19C);
                        if (res == 1) {
                            func_007099C8((s32)entry);
                        } else if (res == 0) {
                            mp_message_queue_append((s32)entry);
                        }
                    }
                }
                ret = 1;
            }
        }
        mp_message_queue_busy = 0;
    }
    return ret;
}
