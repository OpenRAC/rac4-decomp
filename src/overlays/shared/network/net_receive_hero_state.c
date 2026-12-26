#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void func_L00_005BCBF0(void *, void *, s32);
extern void voice_queue_insert(void *, void *);
extern void *team_get_player(void *, s32);
extern s32 net_unpack_input_records(u32, void *);

/* Unpacks a hero state message (copying it first if unaligned), queues it for the addressed hero
   if that hero has network data, and returns the number of bytes used. */
s32 net_receive_hero_state(s32 unused0, s32 unused1, void *connection, u8 *message) {
    u8 buffer[0x98];
    u8 *data;
    s32 payload_size;
    s32 bytes_used;
    void *hero;
    void *ptr;
    struct { u8 b; } flag;

    data = message;
    if ((u32)message & 3) {
        func_L00_005BCBF0(buffer, message, 0x98);
        data = buffer;
    }
    payload_size = net_unpack_input_records((u32)*(s32 *)(data + 0x14) >> 28, data + 0x18);
    bytes_used = payload_size + 0x18;
    if (*(u32 *)(data + 0x14) & 0x1000000) {
        bytes_used = payload_size + 0x29;
    }
    hero = team_get_player(connection, (*(u32 *)(data + 0x14) >> 25) & 1);
    flag.b = 0;
    if (hero != 0) {
        if (*(s32 *)((u8 *)hero + 0x25CC) != 0x9B) {
            ptr = *(void **)((u8 *)hero + 0x2F28);
            if (ptr != 0) {
                flag.b = *(s32 *)((u8 *)ptr + 4) != 0;
            }
        }
    }
    if (flag.b != 0) {
        voice_queue_insert(*(void **)((u8 *)hero + 0x2F28), data);
    }
    return bytes_used;
}
