/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 dme_heap_free(s32 *arg0);
extern void net_conn_disconnect();
extern s32 net_id_table_remove(u16 id);

/* Destroys a peer group: releases its sub-tables, closes the group and per-peer transports,
   frees the peer array and finally the group itself. */
void net_peer_group_destroy(s32 *group) {
    s32 *cur;
    s32 *cur2;
    s32 *t;
    s32 s0;
    u32 s1;

    cur = group;
    if (group == 0) {
        return;
    }
    if (*(s32 *)((u8 *)group + 0x188) != 0) {
        s1 = 0;
        if (*(s32 *)((u8 *)group + 0x1D8) != 0) {
            s0 = 0;
            do {
                u8 *p = *(u8 **)((u8 *)cur + 0x188) + s0;
                s1 += 1;
                s0 += 0x18;
                dme_heap_free((s32 *)p);
                t = group;
                cur = t;
            } while (s1 < *(u32 *)((u8 *)t + 0x1D8));
        }
        dme_heap_free((s32 *)((u8 *)group + 0x188));
        dme_heap_free((s32 *)((u8 *)group + 0x198));
    }
    s1 = 0;
    s0 = 0;
    do {
        if (*(s32 *)((u8 *)group + s0 + 4) != 0) {
            net_conn_disconnect(*group, *(s32 *)((u8 *)group + s0 + 4));
            *(s32 *)((u8 *)group + s0 + 4) = 0;
        }
        s1 += 1;
        s0 += 0xC;
    } while (s1 < 0x20);
    cur2 = group;
    s1 = 0;
    if (*(u16 *)((u8 *)group + 0x19C) != 0) {
        s0 = 0;
        do {
            if (*(s32 *)((u8 *)(s0 + *(s32 *)((u8 *)cur2 + 0x184)) + 4) != 0) {
                net_conn_disconnect(*cur2, *(s32 *)((u8 *)(s0 + *(s32 *)((u8 *)cur2 + 0x184)) + 4), cur2);
            }
            if (*(s32 *)((u8 *)(s0 + *(s32 *)((u8 *)group + 0x184)) + 8) != 0) {
                net_conn_disconnect(*group, *(s32 *)((u8 *)(s0 + *(s32 *)((u8 *)group + 0x184)) + 8));
            }
            s1 += 1;
            dme_heap_free((s32 *)(*(u8 **)((u8 *)group + 0x184) + s0 + 0x4C));
            s0 += 0x50;
            cur2 = group;
        } while (s1 < *(u16 *)((u8 *)group + 0x19C));
    }
    net_id_table_remove(*(u16 *)((u8 *)group + 0x1CC));
    *group = 0;
    dme_heap_free((s32 *)((u8 *)group + 0x190));
    dme_heap_free((s32 *)((u8 *)group + 0x194));
    dme_heap_free((s32 *)((u8 *)group + 0x184));
    dme_heap_free((s32 *)&group);
}
