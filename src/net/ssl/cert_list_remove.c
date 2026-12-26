/* cflags: @ee296 -O2 -G0 */
#include "net_control_list.h"
#include "names/net.h"
#include "names/resident_data.h"

/* Unlinks a certificate from its ring list and returns it, or null if it is not listed. */
NetControlNode *cert_list_remove(NetControlNode *certificate) {
    NetControlNode *p;

    if (certificate == 0) {
        return 0;
    }
    if (certificate == cert_untrusted_list) {
        NetControlNode *next = certificate->next;
        cert_untrusted_list = next;
        if (next != certificate) {
            p = certificate;
            goto unlink;
        }
        cert_untrusted_list = 0;
        p = certificate;
    } else if (certificate == cert_trusted_list) {
        NetControlNode *next = certificate->next;
        cert_trusted_list = next;
        if (next != certificate) {
            p = certificate;
            goto unlink;
        }
        cert_trusted_list = 0;
        p = certificate;
    } else {
        p = certificate;
        while (1) {
            if (p == 0) {
                break;
            }
            if (p == cert_trusted_list || p == cert_untrusted_list) {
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
