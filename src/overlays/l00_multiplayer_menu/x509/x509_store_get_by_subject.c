/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

extern s32 X509_OBJECT_retrieve_by_subject(s32 arg0, s32 arg1, s32 arg2);
extern s32 X509_LOOKUP_ctrl();
extern void x509_object_up_ref(void *);

/* Finds an object of a type and name in the store cache, else asks each lookup method, and
   copies the hit out. Returns 1, 0 if nothing is found, or a method's negative result. */
s32 X509_STORE_get_by_subject(void *store_ctx, s32 type, s32 name, void *out) {
    s32 looked_up[2];
    void *store;
    void *found;
    void *v1;
    s32 i;
    s32 v0;

    store = *(void **)store_ctx;
    found = (void *)X509_OBJECT_retrieve_by_subject(*(s32 *)((u8 *)store + 4), type, name);
    if (found == NULL) {
        i = *(s32 *)((u8 *)store_ctx + 4);
        for (;;) {
            v1 = *(void **)((u8 *)store + 8);
            if (i >= *(s32 *)v1) {
                break;
            }
            v0 = X509_LOOKUP_ctrl(*(s32 *)(*(u8 **)((u8 *)v1 + 4) + i * 4), type, name, looked_up);
            if (v0 < 0) {
                *(s32 *)((u8 *)store_ctx + 4) = v0;
                return v0;
            }
            i += 1;
            if (v0 != 0) {
                found = looked_up;
                break;
            }
        }
        *(s32 *)((u8 *)store_ctx + 4) = 0;
        if (found == NULL) {
            return 0;
        }
    }
    *(s32 *)out = *(s32 *)found;
    *(s32 *)((u8 *)out + 4) = *(s32 *)((u8 *)found + 4);
    x509_object_up_ref(out);
    return 1;
}
