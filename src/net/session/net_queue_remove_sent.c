/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { void *p; s32 f4; } Ent;
typedef struct { Ent ents[8]; s32 f40; s32 count; } Obj;
extern void func_01EB6428(s32, void *);
/* Removes from the queue every node listed in list and empties the list. */
void net_queue_remove_sent(s32 queue, Obj *list) {
    s32 i;
    for (i = 0; i < list->count; i++) {
        Ent *e = &list->ents[i];
        if (e->p != 0) {
            func_01EB6428(queue, e->p);
            e->p = 0;
        }
    }
    list->count = 0;
    list->f40 = 0;
}
