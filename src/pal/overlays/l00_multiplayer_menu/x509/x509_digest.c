/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/levels.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, L39_004F1BB8.c, func_L39_004F2178, func_L39_004F21B0 and func_L39_004F2240. */
typedef struct PalEncodedRecord PalEncodedRecord;
typedef struct PalDigestConfig PalDigestConfig;
typedef struct MenuCertificateStore MenuCertificateStore;
typedef struct PalItemDescriptor PalItemDescriptor;
typedef struct PalDescriptorItem PalDescriptorItem;

extern s32 i2d_X509(PalEncodedRecord *, u8 **);
extern s32 func_L00_00534F68(s32 (*)(PalEncodedRecord *, u8 **), PalDigestConfig *,
                             PalEncodedRecord *, u8 *, u32 *);
extern PalItemDescriptor *x509_lookup_file(void);
extern PalItemDescriptor *x509_hash_dir_lookup(void);
extern PalDescriptorItem *X509_STORE_add_lookup(MenuCertificateStore *, PalItemDescriptor *);
extern s32 func_L00_00541C78(PalDescriptorItem *, s32, const char *, s32, char **);
extern void err_clear_error_pal(void);
extern void ERR_put_error_pal(s32, s32, s32, const char *, s32);

s32 X509_digest(PalEncodedRecord *record, PalDigestConfig *config, u8 *output, u32 *length)
{
    return func_L00_00534F68(i2d_X509, config, record, output, length);
}

/* Adds the default certificate file and directory lookups to a store. Returns 1, or 0 if a
   lookup cannot be created. */
s32 X509_STORE_set_default_paths(MenuCertificateStore *store)
{
    PalDescriptorItem *lookup;

    lookup = X509_STORE_add_lookup(store, x509_lookup_file());
    if (lookup == NULL) {
        return 0;
    }
    func_L00_00541C78(lookup, 1, NULL, 3, NULL);

    lookup = X509_STORE_add_lookup(store, x509_hash_dir_lookup());
    if (lookup == NULL) {
        return 0;
    }
    func_L00_00541C78(lookup, 2, NULL, 3, NULL);

    err_clear_error_pal();
    return 1;
}

/* Loads certificates from a file and a directory into a store. Returns 0 if neither is given or
   neither loads. */
s32 X509_STORE_load_locations(MenuCertificateStore *store, const char *file, const char *path)
{
    PalDescriptorItem *lookup;
    s32 fileResult = -1;
    s32 pathResult = -1;

    if (file != NULL) {
        lookup = X509_STORE_add_lookup(store, x509_lookup_file());
        if (lookup == NULL) {
            return 0;
        }
        fileResult = func_L00_00541C78(lookup, 1, file, 1, NULL);
    }
    if (path != NULL) {
        lookup = X509_STORE_add_lookup(store, x509_hash_dir_lookup());
        if (lookup == NULL) {
            return 0;
        }
        pathResult = func_L00_00541C78(lookup, 2, path, 1, NULL);
    }
    if (fileResult == -1 && pathResult == -1) {
        ERR_put_error_pal(0xB, 0xE2, 0x9E, NULL, 0);
        return 0;
    }
    if (fileResult == 0) {
        if (pathResult == 0) {
            return 0;
        }
        if (pathResult == -1) {
            return 0;
        }
    }
    if (fileResult == -1 && pathResult == 0) {
        return 0;
    }
    if ((fileResult > 0 && pathResult == -1) || (fileResult == -1 && pathResult > 0)) {
        return pathResult < fileResult ? fileResult : pathResult;
    }
    return 1;
}

struct ChainContext;

s32 x509_verify_default_callback(s32 result, struct ChainContext *context)
{
    return result;
}
