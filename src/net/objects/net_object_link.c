/* cflags: @ee296 -O2 -G0 -fno-gcse */
#include "net_transfer_record.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct SharedObject {
    u8 pad[0x4C];
    struct SharedObject *next;
} SharedObject;

typedef struct {
    u8 pad[0x12C];
    SharedObject *update_list;
} NetObjectContext;

extern s32 net_object_get(u32);

/* Append a looked-up node if it is absent from the registration list. */
s32 net_object_link(u32 id)
{
    SharedObject *node = (SharedObject *)net_object_get(id);
    NetObjectContext *context;
    SharedObject *p;

    if (node != NULL) {
        context = (NetObjectContext *)net_object_context;
        p = context->update_list;
        if (p == NULL) {
            context->update_list = node;
            node->next = NULL;
        }
        p = context->update_list;
        while (p != NULL) {
            if (node == p)
                return 0;
            if (p->next == NULL) {
                p->next = node;
                node->next = NULL;
                return 0;
            }
            p = p->next;
        }
    }
    return 0;
}
