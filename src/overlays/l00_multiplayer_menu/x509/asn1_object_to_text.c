/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern u64 func_0012FEB0(u64, u64);
extern s32 obj_nid2sn(s32);
extern s32 obj_nid2ln(s32);
extern s32 obj_obj2nid(s32 arg0);
extern s32 asn1_oid_first_arcs_format[];
extern s32 asn1_oid_next_arc_format[];

typedef struct {
    s32 f0[3];
    s32 length;
    u8 *data;
} Asn1Object;

/* Writes an ASN.1 object identifier as its short or long name, or as dotted numbers, into a
   buffer of the given size. Returns the length written. */
s32 asn1_object_to_text(s8 *out, s32 out_size, Asn1Object *object) {
    u8 buf[0x30];
    s32 arc;
    s32 i = 0;
    s32 written = 0;
    s32 count;
    s32 nid;
    s64 value;
    u8 *bytes;
    void *p;

    if (out_size <= 0) {
        return 0;
    }
    if (object == NULL || object->data == NULL) {
        out[0] = 0;
        return 0;
    }
    nid = obj_obj2nid(object);
    if (nid == 0) {
        count = object->length;
        bytes = object->data;
        i = 0;
        value = 0;
        while (i < object->length) {
            value |= bytes[i] & 0x7F;
            if (!(bytes[i] & 0x80)) {
                break;
            }
            value <<= 7;
            i++;
        }
        i++;
        arc = (s32) func_0012FEB0(value, 0x28);
        if (arc > 2) {
            arc = 2;
        }
        value -= arc * 0x28;
        libc_sprintf(buf, asn1_oid_first_arcs_format, arc, value);
        arc = libc_strlen(buf);
        libc_strncpy(out, buf, out_size);
        out_size -= arc;
        out += arc;
        written += arc;
        value = 0;
        for (; i < count; i++) {
            value |= bytes[i] & 0x7F;
            if (!(bytes[i] & 0x80)) {
                libc_sprintf(buf, asn1_oid_next_arc_format, value);
                arc = libc_strlen(buf);
                if (out_size > 0) {
                    libc_strncpy(out, buf, out_size);
                }
                out_size -= arc;
                out += arc;
                written += arc;
                value = 0;
            }
            value <<= 7;
        }
    } else {
        p = (void *) obj_nid2ln(nid);
        if (p == NULL) {
            p = (void *) obj_nid2sn(nid);
        }
        libc_strncpy(out, p, out_size);
        written = libc_strlen(p);
    }
    out[out_size - 1] = 0;
    return written;
}
