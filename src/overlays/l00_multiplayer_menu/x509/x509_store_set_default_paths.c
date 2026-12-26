/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, L39_004F1BB8.c, PAL's func_L39_004F2178, PAL's func_L39_004F21B0 and PAL's func_L39_004F2240. */
typedef struct PalEncodedRecord PalEncodedRecord;
typedef struct PalDigestConfig PalDigestConfig;
typedef struct MenuCertificateStore MenuCertificateStore;
typedef struct PalItemDescriptor PalItemDescriptor;
typedef struct PalDescriptorItem PalDescriptorItem;

extern s32 i2d_X509(PalEncodedRecord *, u8 **);
extern PalItemDescriptor *x509_lookup_file(void);
extern PalItemDescriptor *x509_hash_dir_lookup(void);
extern PalDescriptorItem *X509_STORE_add_lookup(MenuCertificateStore *, PalItemDescriptor *);
extern s32 X509_LOOKUP_shutdown(PalDescriptorItem *, s32, const char *, s32, char **);
extern void err_clear_error(void);
extern void ERR_put_error(s32, s32, s32, const char *, s32);

/* Adds the default certificate file and directory lookups to a store. Returns 1, or 0 if a
   lookup cannot be created. */
s32 X509_STORE_set_default_paths(MenuCertificateStore *store)
{
    PalDescriptorItem *method_lookup;

    method_lookup = X509_STORE_add_lookup(store, x509_lookup_file());
    if (method_lookup == NULL) {
        return 0;
    }
    X509_LOOKUP_shutdown(method_lookup, 1, NULL, 3, NULL);

    method_lookup = X509_STORE_add_lookup(store, x509_hash_dir_lookup());
    if (method_lookup == NULL) {
        return 0;
    }
    X509_LOOKUP_shutdown(method_lookup, 2, NULL, 3, NULL);

    err_clear_error();
    return 1;
}

struct ChainContext;
