/* cflags: @ee296 -O2 -G0 */
#include "net_control_list.h"

extern s32 func_01EE1758(s32 *, s32 *);
NetControlNode *func_01EE1770(s32 *key) {
    NetControlNode *n = D_0016AC18;
    while (n != 0) {
        if (func_01EE1758(&n->key, key) == 0) {
            return n;
        }
        n = n->next;
        if (n == D_0016AC18) {
            break;
        }
    }
    n = D_0016AC1C;
    while (n != 0) {
        if (func_01EE1758(&n->key, key) == 0) {
            return n;
        }
        n = n->next;
        if (n == D_0016AC1C) {
            break;
        }
    }
    return 0;
}
