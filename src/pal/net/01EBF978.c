/* cflags: @ee296 -O2 -G0 */
#include "common.h"
typedef struct Peer Peer;
struct Peer { u8 pad[0x8C]; Peer *f8C; };
typedef struct { u8 pad[0xC]; Peer *head; } Net;

void func_01EBF978__pal(Net *n, Peer *dead)
{
    Peer *p;
    if (n->head == dead) {
        n->head = dead->f8C;
        return;
    }
    for (p = n->head; p; p = p->f8C) {
        if (dead == p->f8C) {
            p->f8C = dead->f8C;
            break;
        }
    }
}
