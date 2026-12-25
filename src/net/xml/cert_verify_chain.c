/* cflags: @ee296 -O2 -G0 */
#include "net_control_list.h"
#include "names/net.h"

typedef struct {
    u32 sec, day;
} Date;
typedef struct Node {
    u8 pad0[8];
    struct Node *parent;
    u8 padC[8];
    s32 flags;
    u8 pad18[16];
    u32 stamp;
    u8 pad2C[12];
    Date date;
    u8 pad40[40];
    s32 key[4];
    u8 pad78[0x40];
    s32 issuer[4];
} Node;
extern s32 cert_name_compare(s32 *, s32 *);
extern s32 cert_verify_signature(u8 *, u8 *);

/* Checks a certificate's validity period and signature chain up to a trusted root and returns
   its status flags (0x200 for none). */
s32 cert_verify_chain(Node *certificate)
{
    Date d;
    u32 days;
    Node *issuer;
    s32 r;
    if (!certificate)
        return 0x200;
    if (certificate->flags & 4)
        return certificate->flags;
    if (certificate->stamp) {
        days = certificate->stamp / 86400;
        d.day = 2440587 + days;
        d.sec = 43200 + (certificate->stamp - days * 86400);
        if (d.sec >= 86400) {
            d.day++;
            d.sec -= 86400;
        }
        if (d.day >= certificate->date.day && (d.day > certificate->date.day || d.sec >= certificate->date.sec))
            certificate->flags |= 0x100;
    }
    if (!certificate->parent) {
        if (!cert_name_compare(certificate->key, certificate->issuer)) {
            certificate->flags |= 0x40;
            issuer = certificate;
        } else {
            certificate->flags &= ~0x40;
            issuer = (Node *)cert_find(certificate->issuer);
        }
        certificate->parent = issuer;
        if (issuer && !cert_verify_signature((u8 *)certificate, (u8 *)issuer)) {
            if (certificate->flags & 0x40) {
                certificate->flags = (certificate->flags & ~0x18) | 4;
                if (certificate->flags & 0x80)
                    certificate->flags |= 0x10;
            } else
                certificate->flags |= 0x18;
        } else
            certificate->flags = (certificate->flags & ~0x18) | 12;
    }
    if ((certificate->flags & 0x18) != 0x18)
        return certificate->flags;
    if (certificate->flags & 0x40)
        return certificate->flags;
    {
        r = cert_verify_chain(certificate->parent);
        if ((r & 0x18) != 0x18)
            certificate->flags = (certificate->flags & ~0x18) | (r & 0x118) | 4;
    }
    return certificate->flags;
}
