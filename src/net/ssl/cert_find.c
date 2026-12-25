/* cflags: @ee296 -O2 -G0 */
#include "net_control_list.h"
#include "names/net.h"

extern s32 cert_name_compare(s32 *, s32 *);
/* Finds the certificate with the given subject digest in either list, or returns null. */
NetControlNode *cert_find(s32 *name_digest) {
    NetControlNode *certificate = D_0016AC18;
    while (certificate != 0) {
        if (cert_name_compare(&certificate->key, name_digest) == 0) {
            return certificate;
        }
        certificate = certificate->next;
        if (certificate == D_0016AC18) {
            break;
        }
    }
    certificate = D_0016AC1C;
    while (certificate != 0) {
        if (cert_name_compare(&certificate->key, name_digest) == 0) {
            return certificate;
        }
        certificate = certificate->next;
        if (certificate == D_0016AC1C) {
            break;
        }
    }
    return 0;
}
