/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"

typedef struct Node { char _p0[0x4C]; struct Node *f4C; } Node;
typedef struct { char _p0[0x12C]; Node *f12C; } Ctx;
extern Ctx *net_object_context;
extern Node *func_01EC98E8(s32);
/* Removes the object with this id from the manager's linked list, if present. Returns 0. */
s32 func_01EC9858(s32 id) {
    Node *object = func_01EC98E8(id);
    Ctx *manager;
    Node *node;
    if (object != 0) {
        manager = net_object_context;
        if (object == manager->f12C) {
            manager->f12C = object->f4C;
        } else {
            node = manager->f12C;
            while (node != 0) {
                if (object == node->f4C) {
                    node->f4C = object->f4C;
                    break;
                }
                node = node->f4C;
            }
        }
        object->f4C = 0;
    }
    return 0;
}
