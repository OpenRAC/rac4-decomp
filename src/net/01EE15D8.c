/* cflags: @ee296 -O2 -G0 */
#include "net_control_list.h"

extern void func_01EE1A10(s32);
NetControlNode *func_01EE15D8(NetControlNode *o) {
    NetControlNode *f;
    NetControlNode **head;
    NetControlNode *h;
    if (o == 0) {
        return 0;
    }
    f = func_01EE1770(&o->key);
    if (f != 0) {
        if (f->flags & 0x80) {
            return 0;
        }
        func_01EE1A10((s32)func_01EE1690(f));
    }
    if (o->flags & 0x80) {
        head = &D_0016AC18;
    } else {
        head = &D_0016AC1C;
    }
    h = *head;
    if (h == 0) {
        *head = o;
        o->previous = o;
        o->next = o;
    } else {
        NetControlNode *t = h->previous;
        o->next = h;
        o->previous = t;
        t->next = o;
        o->next->previous = o;
    }
    return o;
}
