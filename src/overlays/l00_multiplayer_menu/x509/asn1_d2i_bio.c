/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 *p;
    s32 f4;
    s32 f8;
    s32 inf;
    s32 tag;
    s32 xclass;
    s64 slen;
    u8 *max;
    u8 *q;
    u8 **pp;
    s32 line;
} Asn1ReadHeader;

typedef struct {
    s32 f0;
    u8 *data;
} BufMem;

extern void ERR_put_error(int, int, int, int, int);
extern s32 func_L00_00516990(void *, u8 *, s32);
extern BufMem *func_L00_00516F10(void);
extern void buf_mem_free(BufMem *);
extern s32 func_L00_00516FC0(BufMem *, s32);
extern void err_clear_error(void);
extern void err_get_error(void);
extern s64 err_peek_error(void);
extern s32 ASN1_get_object(u8 **pp, s64 *len, s32 *tagOut, s32 *classOut, s64 remain);

/* Reads one DER object from a BIO into a growing buffer, following indefinite-length nesting,
   then decodes it with `d2i` into `out`. Returns the object, or null on a read or memory error. */
void *ASN1_d2i_bio(void *(*xnew)(void), void *(*d2i)(void *, u8 **, s32), void *in, void *out) {
    BufMem *buffer;
    u8 *p;
    s32 count;
    void *ret = 0;
    Asn1ReadHeader header;
    s32 bytes_wanted = 8;
    s32 eos_depth = 0;
    s32 offset = 0;
    s32 length = 0;

    buffer = func_L00_00516F10();
    if (buffer == 0) {
        ERR_put_error(0xD, 0x68, 0x21, 0, 0);
        return 0;
    }

    err_clear_error();
    for (;;) {
        if (bytes_wanted >= length - offset) {
            bytes_wanted -= length - offset;
            if (!func_L00_00516FC0(buffer, length + bytes_wanted)) {
                ERR_put_error(0xD, 0x68, 0x21, 0, 0);
                goto err;
            }
            count = func_L00_00516990(in, &buffer->data[length], bytes_wanted);
            if (count < 0 && length - offset == 0) {
                ERR_put_error(0xD, 0x68, 0x80, 0, 0);
                goto err;
            }
            if (count > 0)
                length += count;
        }

        p = &buffer->data[offset];
        header.p = p;
        header.inf = ASN1_get_object(&header.p, &header.slen, &header.tag, &header.xclass, length - offset);
        if (header.inf & 0x80) {
            if ((s32)(err_peek_error() & 0xFFF) != 0x89)
                goto err;
            else
                err_get_error();
        }
        count = header.p - p;
        offset += count;

        if (header.inf & 1) {
            eos_depth++;
            bytes_wanted = 8;
        } else if (eos_depth && header.slen == 0 && header.tag == 0) {
            eos_depth--;
            if (eos_depth <= 0)
                break;
            else
                bytes_wanted = 8;
        } else {
            bytes_wanted = (s32)header.slen;
            if (bytes_wanted > length - offset) {
                bytes_wanted -= length - offset;
                if (!func_L00_00516FC0(buffer, length + bytes_wanted)) {
                    ERR_put_error(0xD, 0x68, 0x21, 0, 0);
                    goto err;
                }
                while (bytes_wanted > 0) {
                    count = func_L00_00516990(in, &buffer->data[length], bytes_wanted);
                    if (count <= 0) {
                        ERR_put_error(0xD, 0x68, 0x80, 0, 0);
                        goto err;
                    }
                    length += count;
                    bytes_wanted -= count;
                }
            }
            offset += (s32)header.slen;
            if (eos_depth <= 0)
                break;
            else
                bytes_wanted = 8;
        }
    }

    p = buffer->data;
    ret = d2i(out, &p, offset);
err:
    if (buffer != 0)
        buf_mem_free(buffer);
    return ret;
}
