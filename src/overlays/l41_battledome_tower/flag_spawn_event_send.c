/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l41_battledome_tower/flag_spawn_event_send.c, with the US names. */
#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct __attribute__((packed, aligned(4))) Block12 {
    s64 head;
    s32 tail;
} Block12;

extern s32 guber_type7_spawn_event(s16, s16, void **, s32 *);
extern void guber_event_write(void *, void *, s32);

/* Opens a 0x50 packet and appends two 12-byte blocks plus two words. */
s32 flag_spawn_event_send(s32 *owner, void *first, void *second, s16 kind, s32 word0, s32 word1)
{
    Block12 copy;
    void *packet;
    s32 result;
    s32 a;
    s32 b;

    copy = *(Block12 *)second;
    packet = NULL;
    result = guber_type7_spawn_event(kind, 0x50, &packet, owner);
    if (packet != NULL) {
        guber_event_write(packet, first, 0xC);
        guber_event_write(packet, &copy, 0xC);
        a = word0;
        guber_event_write(packet, &a, 4);
        b = word1;
        guber_event_write(packet, &b, 4);
    }
    return result;
}
