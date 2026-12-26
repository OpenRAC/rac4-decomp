#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct Msg {
    char _p0[0x14];
    u32 x14;
    u8 x18[0x80];
} Msg;

extern void func_005BDDC8(void *, void *, s32);
extern s32 net_unpack_input_records(u32, void *);
extern u8 *team_get_player(s32, s32);
extern void voice_queue_insert(void *, void *);

/* Unpacks a hero state message (copying it first if unaligned), queues it for the addressed hero
   if that hero has network data, and returns the number of bytes used. */
s32 net_receive_hero_state(s32 arg0, s32 arg1, s32 id, Msg *msg) {
    Msg copy;
    s32 n;
    s32 len;
    u8 *obj;
    s64 ok;

    if ((u32)msg & 3) {
        func_005BDDC8(&copy, msg, 0x98);
        msg = &copy;
    }
    n = net_unpack_input_records(msg->x14 >> 28, msg->x18);
    len = (msg->x14 & 0x1000000) ? n + 0x29 : n + 0x18;
    obj = team_get_player(id, (msg->x14 >> 25) & 1);
    ok = 0;
    if (obj != NULL && *(s32 *)(obj + 0x25CC) != 0x9B && *(u8 **)(obj + 0x2F28) != NULL) {
        s32 b = *(u32 *)(*(u8 **)(obj + 0x2F28) + 4) != 0;
        ok = b;
    }
    if ((ok & 0xFF) != 0) {
        voice_queue_insert(*(void **)(obj + 0x2F28), msg);
    }
    return len;
}
