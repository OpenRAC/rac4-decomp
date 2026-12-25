/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_004F97C0 (src/levels/39_multiplayer_menu/L39_004F8A78.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct S_004F8A78 { s32 length; s32 type; u8 *data; long flags; } S_004F8A78;

extern s32 ASN1_object_size(s32, s32, s32);

extern void ASN1_put_object(u8 **, s32, s32, s32, s32);

extern void *libc_memcpy(void *, const void *, unsigned int);

typedef struct S_004F8B88 { s32 length; s32 type; u8 *data; s32 pad; s64 flags; } S_004F8B88;

extern void *func_L39_004BEED8(s32);

extern void func_L39_004BEF28(void *);

extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

extern s32 ASN1_object_size(s32, s32, s32);

extern void ASN1_put_object(u8 **, s32, s32, s32, s32);

extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

typedef struct S_004F8EB8_buf { s32 length; char *data; s32 max; } S_004F8EB8_buf;

typedef struct S_004F8EB8_ctx {
    u8 *p;
    s32 eos;
    s32 error;
    s32 inf;
    s32 tag;
    s32 xclass;
    long slen;
    u8 *max;
    u8 *q;
    u8 **pp;
    s32 line;
} S_004F8EB8_ctx;

extern void *func_L39_004BEED8(s32);

extern void func_L39_004BEF28(void *);

extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

extern void *func_L39_004BEED8(s32);

extern void func_L39_004BEF28(void *);

typedef struct S_004F9340 { s32 len; s32 type; u8 *data; } S_004F9340;

extern void *func_L39_004BEED8(s32);

extern void func_L39_004BEF28(void *);

extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);

typedef struct S_004F9728 { u32 len; s32 type; u8 *data; } S_004F9728;

typedef struct Asn1Object { const char *sn; const char *ln; s32 nid; s32 length; u8 *data; } Asn1Object;
extern s32 ASN1_object_size(s32, s32, s32);
extern void ASN1_put_object(u8 **, s32, s32, s32, s32);
extern void *libc_memcpy(void *, const void *, unsigned int);

/* Encodes an OBJECT IDENTIFIER (tag 6) from its stored content bytes. With a null `pp` returns
   the size of the encoding, otherwise writes it and returns the content length. */
s32 i2d_ASN1_OBJECT(Asn1Object *object, s32 *pp) {
    u8 *p;

    if (object == 0 || object->data == 0) {
        return 0;
    }
    if (pp == 0) {
        return ASN1_object_size(0, object->length, 6);
    }
    p = (u8 *)*pp;
    ASN1_put_object(&p, 0, object->length, 6, 0);
    libc_memcpy(p, object->data, object->length);
    p += object->length;
    *pp = (s32)p;
    return object->length;
}
