/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "pal/network_time.h"

typedef struct { u32 f0; u32 f4; u32 f8; u32 fC; u32 f10; } Tag;
typedef struct { u8 hash[0x10]; char name[0x40]; } Names;
typedef struct {
    u8 f0[0x10];
    u32 version;
    s32 f14;
    u32 algorithm;
    u32 serial_length;
    u32 key_length;
    u32 exponent;
    u8 f28[8];
    TimeValue start;
    TimeValue end;
    u8 serial[0x14];
    u8 digest[0x14];
    Names subject;
    Names issuer;
    u8 key[0x100];
    u8 signature[0x100];
} Certificate;

extern char D_0019AA20[];
extern char D_0019AAF0[];
extern void func_0011EAA0(char *file, s32 line, char *expr);
extern void *func_0011A370(void *, const void *, u32);
extern void func_01EB0D18(const void *, s32, void *);
extern void func_01EB1040(const void *, s32, void *);
extern void func_01EB1B30(const void *, s32, void *);
extern void func_01EB30C8(const void *, s32, void *, s32);
extern s32 func_01EE1550(const void *key, s32 length);
extern s32 func_01EE1808(Tag *t, u8 *p);
extern u32 func_01EE1DD8(Certificate *cert, u8 *p, u32 size);

/* Reads an encoded certificate: its body, whose digest is kept for the check, the signature
   method and the signature; returns the bytes read, or 0 if they are not length.
   The two do { } while (0) keep the statements after them apart when they are scheduled. */
s32 func_01EE1AE8__pal(Certificate *cert, u8 *p, s32 length)
{
    Tag item;
    u8 unused[0x14]; /* never used, but the disc keeps room for it in the frame */
    u32 parsed;
    u32 n;
    u32 body;
    u32 size;
    u32 method;
    u32 algorithm;
    u8 *start;

    parsed = 0;
    n = func_01EE1808(&item, p);
    p += n;
    parsed += n;
    if (item.f0 != 0x30) {
        return 0;
    }
    start = p;
    n = func_01EE1808(&item, p);
    p += n;
    parsed += n;
    if (item.f0 != 0x30) {
        return 0;
    }
    size = n + item.f10;
    body = func_01EE1DD8(cert, p, item.f10);
    if (body != item.f10) {
        return 0;
    }
    p += body;
    parsed += body;
    switch (cert->algorithm) {
    case 1:
        func_01EB0D18(start, size, cert->digest + 4);
        break;
    case 2:
        func_01EB1040(start, size, cert->digest + 4);
        break;
    case 3:
        func_01EB1B30(start, size, cert->digest + 4);
        break;
    case 4:
        func_01EB30C8(start, size, cert->digest, sizeof(cert->digest));
        break;
    default:
        return 0;
    }
    n = func_01EE1808(&item, p);
    p += n;
    parsed += n;
    if (item.f0 != 0x30) {
        goto invalid;
    }
    n = func_01EE1808(&item, p);
    p += n;
    parsed += n;
    if (item.f0 != 6) {
        goto invalid;
    }
    do {
        method = func_01EE1550(p, item.f10);
    } while (0);
    p += item.f10;
    parsed += item.f10;
    switch (method) {
    case 8:
        algorithm = 1;
        break;
    case 9:
        algorithm = 2;
        break;
    case 10:
        algorithm = 3;
        break;
    case 11:
        algorithm = 4;
        break;
    default:
        return 0;
    }
    if (algorithm != cert->algorithm) {
        cert->f14 &= ~0x10;
        cert->f14 |= 8;
    }
    n = func_01EE1808(&item, p);
    p += n;
    parsed += n;
    if (item.f0 != 5) {
        func_0011EAA0(D_0019AA20, 768, D_0019AAF0);
    }
    do {
        parsed += item.f10;
    } while (0);
    p += item.f10;
    n = func_01EE1808(&item, p);
    p += n;
    parsed += n;
    if (item.f0 == 3) {
        func_0011A370(cert->signature + sizeof(cert->signature) - item.f10, p, item.f10);
    } else {
    invalid:
        return 0;
    }
    parsed += item.f10;
    return parsed == length ? parsed : 0;
}
