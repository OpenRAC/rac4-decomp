/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Node { char _p0[0x4C]; struct Node *next; } Node;
typedef struct { char _p0[0x12C]; Node *first_object; } Ctx;
extern Ctx *net_object_context;
extern Node *net_object_get(s32);
/* Removes the object with this id from the manager's linked list, if present. Returns 0. */
s32 net_object_unlink(s32 id) {
    Node *object = net_object_get(id);
    Ctx *manager;
    Node *node;
    if (object != 0) {
        manager = net_object_context;
        if (object == manager->first_object) {
            manager->first_object = object->next;
        } else {
            node = manager->first_object;
            while (node != 0) {
                if (object == node->next) {
                    node->next = object->next;
                    break;
                }
                node = node->next;
            }
        }
        object->next = 0;
    }
    return 0;
}
