/* cflags: @ee296 -O2 -G0 */
#include "net_control_list.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void cert_destroy(s32);
/* Adds a certificate to the trusted or the ordinary list, replacing one with the same subject
   that is not trusted. Returns it, or null if it would replace a trusted one. */
NetControlNode *cert_list_add(NetControlNode *certificate) {
    NetControlNode *existing;
    NetControlNode **head;
    NetControlNode *h;
    if (certificate == 0) {
        return 0;
    }
    existing = cert_find(&certificate->key);
    if (existing != 0) {
        if (existing->flags & 0x80) {
            return 0;
        }
        cert_destroy((s32)cert_list_remove(existing));
    }
    if (certificate->flags & 0x80) {
        head = &cert_trusted_list;
    } else {
        head = &cert_untrusted_list;
    }
    h = *head;
    if (h == 0) {
        *head = certificate;
        certificate->previous = certificate;
        certificate->next = certificate;
    } else {
        NetControlNode *t = h->previous;
        certificate->next = h;
        certificate->previous = t;
        t->next = certificate;
        certificate->next->previous = certificate;
    }
    return certificate;
}
