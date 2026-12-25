/* cflags: @ee296 -O2 -G0 */
#include "net_control_list.h"
#include "names/net.h"

/* Unlinks a certificate from its ring list and returns it, or null if it is not listed. */
NetControlNode *cert_list_remove(NetControlNode *certificate) {
    NetControlNode *p;

    if (certificate == 0) {
        return 0;
    }
    if (certificate == D_0016AC1C) {
        NetControlNode *next = certificate->next;
        D_0016AC1C = next;
        if (next != certificate) {
            p = certificate;
            goto unlink;
        }
        D_0016AC1C = 0;
        p = certificate;
    } else if (certificate == D_0016AC18) {
        NetControlNode *next = certificate->next;
        D_0016AC18 = next;
        if (next != certificate) {
            p = certificate;
            goto unlink;
        }
        D_0016AC18 = 0;
        p = certificate;
    } else {
        p = certificate;
        while (1) {
            if (p == 0) {
                break;
            }
            if (p == D_0016AC18 || p == D_0016AC1C) {
                break;
            }
            p = p->next;
            if (p == certificate) {
                p = 0;
                break;
            }
        }
    }
unlink:
    if (p == 0) {
        return 0;
    }
    certificate->next->previous = certificate->previous;
    certificate->previous->next = certificate->next;
    return certificate;
}
