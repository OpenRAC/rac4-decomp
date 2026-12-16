/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "pal/menu_buffer_handle.h"

typedef struct {
    u8 pad0[0x64];
    u8 *readKey;
    u8 *writeKey;
    u8 pad6C[0xA4 - 0x6C];
    s32 length;
    u8 data[1];
} KeyBlock;

typedef struct {
    u8 pad0[8];
    u8 iv[0xAC - 8];
    void *cipher;
} Session;

typedef struct {
    s32 type;
    PalMenuBufferHandle *digest;
    u8 *context;
} Direction;

typedef struct Type1 {
    u8 pad0[0x50];
    KeyBlock *block;
    u8 pad54[0x68 - 0x54];
    Direction read;
    Direction write;
    void (*release)(PalMenuBufferHandle *);
    u8 pad84[0xB0 - 0x84];
    Session *session;
} Type1;

extern s32 func_L00_005066D0(void *, void **, void **);
extern void func_L00_00502400(u8 *, s32);
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);
extern void *func_L00_0051A740(void);
extern s32 func_L00_00519990(void *, void *);
extern s32 func_L00_0051A6E0(void *);
extern void *func_L00_0051A350(void);
extern s32 func_L00_0051A258(u8 *);
extern void func_L00_0051ACB8(PalMenuBufferHandle *);
extern s32 func_L00_0051A6F8(void *);
extern void func_L00_004FDD40(Type1 *);
extern s32 func_L00_0051A3D0(u8 *, s32, s32, s32);
extern s32 func_L00_0051A450(u8 *, s32, s32, s32);

/* Set up both directional contexts and assign their halves of the key block. */
s32 func_L00_004FDCB8(Type1 *s, s32 client)
{
    void *enc;
    void *md;
    Direction *pair[2];
    s32 i;
    u8 *write;
    u8 *read;
    s32 size;

    if (!func_L00_005066D0(s->session->cipher, &enc, &md)) {
        func_L00_00502400((u8 *)s, 1);
        func_L00_004F84C8(0x14, 0x7C, 0xCE, 0, 0);
        return 0;
    }
    pair[0] = &s->read;
    pair[1] = &s->write;
    for (i = 0; i < 2; i++) {
        if (!pair[i]->digest && !(pair[i]->digest = func_L00_0051A740())) {
            goto error;
        }
        if (!func_L00_00519990(pair[i]->digest, md)) {
            goto error;
        }
        pair[i]->type = func_L00_0051A6E0(md);
        if (!pair[i]->context && !(pair[i]->context = func_L00_0051A350())) {
            goto error;
        }
        if (!func_L00_0051A258(pair[i]->context)) {
            goto error;
        }
    }

    s->release = func_L00_0051ACB8;
    write = s->write.context;
    read = s->read.context;
    size = func_L00_0051A6F8(enc);
    s->block->length = size * 2;
    func_L00_004FDD40(s);
    if (!func_L00_0051A3D0(write, (s32)enc, (s32)(s->block->data + (client ? size : 0)), (s32)s->session->iv)) {
        goto error;
    }
    if (!func_L00_0051A450(read, (s32)enc, (s32)(s->block->data + (client ? 0 : size)), (s32)s->session->iv)) {
        goto error;
    }
    s->block->readKey = s->block->data + (client ? 0 : size);
    s->block->writeKey = s->block->data + (client ? size : 0);
    return 1;

error:
    func_L00_004F84C8(0x14, 0x7C, 0x21, 0, 0);
    return 0;
}
