/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x4];
    s32 f4;
    void *f8;
};

extern s32 i2d_ASN1_OBJECT(s32, void *);
extern void ASN1_put_object(void *, s32, s32, s32, s32);
extern s32 ASN1_object_size(s32, s32, s32);
extern s32 i2d_ASN1_bytes_default(void *arg0, s32 arg1);

/* Computes a combined size of two parts, then optionally serializes both into a cursor. */
s32 func_L00_00546458(Type1 *arg0, s32 *arg1) {
    s32 cur;
    s32 size;
    s32 ret;

    if (arg0 == NULL) {
        return 0;
    }
    size = i2d_ASN1_OBJECT(arg0->f4, NULL);
    size += i2d_ASN1_bytes_default(arg0->f8, 0);
    ret = ASN1_object_size(1, size, 0x10);
    if (arg1 == NULL) {
        return ret;
    }
    cur = *arg1;
    ASN1_put_object(&cur, 1, size, 0x10, 0);
    i2d_ASN1_OBJECT(arg0->f4, &cur);
    i2d_ASN1_bytes_default(arg0->f8, (s32)&cur);
    *arg1 = cur;
    return ret;
}
