/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 cache;
    void *certs;
    void *get_cert_methods;
    void *verify;
    void *verify_cb;
    struct { void *sk; s32 dummy; } ex_data;
    s32 references;
    s32 depth;
} STORE_004F19E8;
extern void *D_004A1AFC __attribute__((section(".data")));
extern void func_L00_004FAD28(void *);
extern void func_L00_0052D890(s32 *);
extern void func_L00_00541C38(void *);
extern void func_L00_00541BE0(void *);
extern void func_L00_00508338(void *);
extern void func_L00_0051AC70(void *, void *, void *);
extern void func_L00_004F8C38(void *, void *);
extern void func_L00_004F89B0(void *);

/* Releases a certificate store: its lookup methods, extra data and certificates. */
void func_L00_0052D8D0(STORE_004F19E8 *store) {
    s32 *methods;
    s32 i;

    methods = store->get_cert_methods;
    for (i = 0; i < methods[0]; i++) {
        void *lookup = ((void **)methods[1])[i];
        func_L00_00541C38(lookup);
        func_L00_00541BE0(lookup);
    }
    func_L00_00508338(methods);
    func_L00_0051AC70(D_004A1AFC, store, &store->ex_data);
    func_L00_004F8C38(store->certs, func_L00_0052D890);
    func_L00_004F89B0(store->certs);
    func_L00_004FAD28(store);
}
