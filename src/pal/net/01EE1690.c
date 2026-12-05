/* cflags: @ee296 -O2 -G0 */
#include "net_control_list.h"

NetControlNode *func_01EE1690__pal(NetControlNode *o) {
    NetControlNode *p;

    if (o == 0) {
        return 0;
    }
    if (o == D_0016AC1C) {
        NetControlNode *next = o->next;
        D_0016AC1C = next;
        if (next != o) {
            p = o;
            goto unlink;
        }
        D_0016AC1C = 0;
        p = o;
    } else if (o == D_0016AC18) {
        NetControlNode *next = o->next;
        D_0016AC18 = next;
        if (next != o) {
            p = o;
            goto unlink;
        }
        D_0016AC18 = 0;
        p = o;
    } else {
        p = o;
        while (1) {
            if (p == 0) {
                break;
            }
            if (p == D_0016AC18 || p == D_0016AC1C) {
                break;
            }
            p = p->next;
            if (p == o) {
                p = 0;
                break;
            }
        }
    }
unlink:
    if (p == 0) {
        return 0;
    }
    o->next->previous = o->previous;
    o->previous->next = o->next;
    return o;
}
