/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memset(void *, s32, s32);
extern void libc_assert_fail(char *file, s32 line, char *expr);
extern s32 cert_list_add(void *);
extern void cert_destroy(void *);
extern s32 cert_parse(void *, void *, s32);
extern s32 cert_verify_chain(void *);
extern void *D_0016AC20;
extern char D_0019A510[];
extern char D_0019A9A0[];
extern char D_0019A9E8[];
extern char D_0019AA10[];

/* Allocates a certificate record with the given flags and release routine, loading the built-in
   certificate first. Returns null without an allocator or memory. */
void *cert_create(flags, alloc, release, arg3)
s32 flags;
void *(*alloc)();
s32 release;
s32 arg3;
{
    void **p;
    s32 temp_s1;
    void *temp_v0;
    void *temp_v0_2;
    void *var_v0;

    var_v0 = NULL;
    if (alloc != NULL) {
        if (flags != 0x80) {
            p = (void **) &D_0016AC20;
            if (*p == NULL) {
                temp_v0 = cert_create(0x80);
                if (cert_parse(temp_v0, D_0019A510, 0x3BE) != 0x3BE) {
                    libc_assert_fail(D_0019A9A0, 0x201, D_0019A9E8);
                }
                temp_s1 = cert_verify_chain(temp_v0);
                if (cert_list_add(temp_v0) == 0) {
                    cert_destroy(temp_v0);
                } else {
                    *p = temp_v0;
                }
                if (temp_s1 != 0xD4) {
                    libc_assert_fail(D_0019A9A0, 0x20F, D_0019AA10);
                }
            }
        }
        temp_v0_2 = alloc(0x308);
        if (temp_v0_2 != NULL) {
            libc_memset(temp_v0_2, 0, 0x308);
            ((s32 *) temp_v0_2)[5] = flags;
            ((s32 *) temp_v0_2)[3] = release;
            ((s32 *) temp_v0_2)[10] = arg3;
        }
        var_v0 = temp_v0_2;
    }
    return var_v0;
}
