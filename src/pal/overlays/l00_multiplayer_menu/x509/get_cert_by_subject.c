/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from OpenRAC/rac3-decomp func_L39_00500EC8. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern s32 func_L00_00516F10(void);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 libc_strlen(const char *);
extern s32 libc_sprintf(char *, const char *, ...);
extern s32 func_00127368(const char *, void *);
extern char D_L00_004B0420[];
extern char D_L00_004B0428[];
extern char D_L00_004B0438[];

typedef struct S_004DB110 {
    s32 unk0;
    char *buf;
} S_004DB110;

typedef struct L {
    s32 unk0;
    s32 count;
    char **names;
    s32 *values;
    s32 capacity;
} L;

typedef struct T {
    s32 unk0;
    s32 unk4;
} T;

typedef struct S {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    L *list;
    T *unk10;
} S;

typedef struct A {
    s32 unk0;
    void *unk4;
    char pad8[0x14];
    char unk1C[0x14];
    void *unk30;
    char pad34[0x1C];
} A;

typedef struct C {
    s32 mode;
    void *arg;
} C;

extern void buf_mem_free(S_004DB110 *);
extern s32 func_L00_00516FC0(S_004DB110 *, s32);
extern long X509_NAME_hash(void *);
extern s32 x509_load_cert_file(S *, char *, s32);
extern s32 crypto_lock(s32, s32, char *, s32);
extern s32 *lh_retrieve(s32, C *);

/* Looks up a certificate or CRL by subject name in the lookup directories: builds hashed file
   names, loads each file that exists, then searches the store and copies the found entry to out.
   Returns 1 if found. */
s32 get_cert_by_subject(S *lookup, s32 type, void *name, s32 *out_object) {
    A a;
    char st[0x70];
    C c;
    s32 result;
    long id;
    S_004DB110 *ctx;
    L *list;
    s32 i;
    s32 suffix_index;
    s32 *r;
    const char *suffix = D_L00_004B0420;

    ctx = 0;
    result = 0;
    if (name == 0) {
        return 0;
    }
    c.mode = type;
    if (type == 1) {
        a.unk30 = name;
        a.unk4 = a.unk1C;
        c.arg = &a;
    } else if (type != 2) {
        ERR_put_error(0xB, 0xD8, 0xA5, 0, 0);
        goto end;
    }
    ctx = (S_004DB110 *)func_L00_00516F10();
    if (ctx == 0) {
        ERR_put_error(0xB, 0xD8, 0x807, 0, 0);
        goto end;
    }
    list = lookup->list;
    id = X509_NAME_hash(name);
    for (i = 0; i < list->count; i++) {
        if (func_L00_00516FC0(ctx, libc_strlen(list->names[i]) + 0x11) == 0) {
            ERR_put_error(0xB, 0xD8, 0x21, 0, 0);
            goto end;
        }
        suffix_index = 0;
        for (;;) {
            libc_sprintf(ctx->buf, D_L00_004B0428, list->names[i], id, suffix, suffix_index);
            suffix_index++;
            if (func_00127368(ctx->buf, st) < 0) {
                break;
            }
            if (type == 1) {
                if (x509_load_cert_file(lookup, ctx->buf, list->values[i]) == 0) {
                    break;
                }
            }
        }
        crypto_lock(5, 0xB, D_L00_004B0438, 0x135);
        r = lh_retrieve(lookup->unk10->unk4, &c);
        crypto_lock(6, 0xB, D_L00_004B0438, 0x138);
        if (r != 0) {
            result = 1;
            out_object[0] = r[0];
            out_object[1] = r[1];
            goto end;
        }
    }
end:
    if (ctx != 0) {
        buf_mem_free(ctx);
    }
    return result;
}
