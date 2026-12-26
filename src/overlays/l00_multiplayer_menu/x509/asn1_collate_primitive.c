/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"

extern void libc_memcpy(u8 *, u8 *, s32);
extern void func_004FAD28(void *);
extern void func_005362F8(void *);
extern void ERR_put_error(int, int, int, int, int);
extern s32 buf_mem_grow(void *, s32);
extern s32 asn1_Finish(void *object);
extern s32 d2i_ASN1_bytes(void *, void *, s32, s32, s32);
extern s32 asn1_check_infinite_end(void *, s32);

typedef struct {
    s32 cursor;
    s32 eos;
    s32 f8;
    s32 header_flags;
    s32 f10;
    s32 f14;
    s64 remaining;
    s32 end;
    s32 mark;
} Asn1ParseContext;

typedef struct {
    s32 length;
    s32 f4;
    u8 *data;
} Asn1String;

typedef struct {
    s32 f0;
    u8 *data;
    s32 f8;
} BufMem;

typedef struct {
    s32 f0;
    s32 f4;
    void *data;
} Type4;

/* Reads chunks from a stream into a growing buffer, then hands the buffer to the owner. */
s32 asn1_collate_primitive(Type4 *arg0, Asn1ParseContext *arg1) {
    BufMem buf;
    Asn1String *chunk;
    s32 total;
    s32 err;
    s32 cur;

    chunk = NULL;
    buf.f0 = 0;
    buf.f8 = 0;
    buf.data = 0;
    if (arg0 == NULL) {
        err = 0x23;
        goto fail;
    }
    total = 0;
    while (1) {
        if (arg1->header_flags & 1) {
            arg1->eos = asn1_check_infinite_end(arg1, arg1->end - arg1->cursor);
            if (arg1->eos != 0) {
                break;
            }
        } else if (arg1->remaining <= 0) {
            break;
        }
        cur = arg1->cursor;
        arg1->mark = cur;
        if (d2i_ASN1_bytes(&chunk, arg1, arg1->end - cur, arg1->f10, arg1->f14) == 0) {
            err = 0x80D;
            goto fail;
        }
        if (buf_mem_grow(&buf, total + chunk->length) == 0) {
            err = 0x807;
            goto fail;
        }
        libc_memcpy(buf.data + total, chunk->data, chunk->length);
        if (!(arg1->header_flags & 1)) {
            arg1->remaining -= arg1->cursor - arg1->mark;
        }
        total += chunk->length;
    }
    if (asn1_Finish(arg1) != 0) {
        arg0->f0 = total;
        if (arg0->data != NULL) {
            func_004FAD28(arg0->data);
        }
        arg0->data = buf.data;
        if (chunk != NULL) {
            func_005362F8(chunk);
        }
        return 1;
    }
    goto report;
fail:
    arg1->f8 = err;
report:
    ERR_put_error(0xD, 0x67, arg1->f8, 0, 0);
    if (chunk != NULL) {
        func_005362F8(chunk);
    }
    if (buf.data != NULL) {
        func_004FAD28(buf.data);
    }
    return 0;
}
