/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004BA760 (src/levels/39_multiplayer_menu/L39_004B9C88.c, GPL-3.0), with the European server names. */
#include "common.h"
#include "dnas.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_004F9650(s32, s32, s32, u32);

extern s32 func_L00_0050CF78(void);
extern void *func_L00_00508B00(void);
extern void X509_NAME_oneline(void *, void *, s32);
extern s32 ssl_dispatch_name_count(void *);
extern void *ssl_dispatch_name_entry(void *, s32);
extern s32 func_L00_004F8298(void *, s32, s32 *, s64 *, s32 *, char **, s32 *);
extern char *func_L00_004F87F8(s32, s64, s32);
extern s32 libc_strcmp(char *, char *);
extern void libc_strncpy(void *, void *, s32);
extern char D_004AC028[];
extern char D_004AC038[];

/* Overwrite size bytes of scratch space at p. */
static __inline__ void fill_random(u8 *p, u32 size) {
    u32 i;

    for (i = 0; i < size; i++) {
        p[i] = func_L00_0050CF78() / 2147483647.0f * 256.0f;
    }
}

/* Check the subject name in cert against the expected DNAS gateway.
 * Return zero for a match or -1. */
s32 func_L00_004F6A60(void *cert) {
    u8 subject_text[0x2000];
    u8 expected[0x100];
    s32 oid_length;
    s64 oid;
    s32 value_type;
    char *value;
    s32 value_length;
    void *subject;
    s32 count;
    s32 i;
    s32 ret;
    char *attribute;

    subject = func_L00_00508B00();
    X509_NAME_oneline(subject, subject_text, 0x2000);
    count = ssl_dispatch_name_count(subject);
    for (i = 0; i < count; i++) {
        if (func_L00_004F8298(ssl_dispatch_name_entry(subject, i), 0, &oid_length, &oid, &value_type, &value, &value_length)) {
            attribute = func_L00_004F87F8(oid_length, oid, 0);
            if (libc_strcmp(attribute ? attribute : D_004AC028, D_004AC038) == 0) {
                break;
            }
        }
    }
    if (i == count) {
        ret = -1;
    } else {
        DNAS_BEGIN(func_L00_004F6A60, 0, func_L00_004F9650);
        libc_strncpy(expected, DNAS_STRING("gate1.eu.dnas.playstation.org"), 0x100);
        DNAS_END(func_L00_004F6A60, 0, func_L00_004F9650);
        ret = 0;
        if (libc_strcmp(value, (char *)expected) != 0) {
            ret = -1;
        }
    }
    fill_random(subject_text, 0x2000);
    fill_random(expected, 0x100);
    return ret;
}
