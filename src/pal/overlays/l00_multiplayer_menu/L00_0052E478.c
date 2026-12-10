/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, L39_004F1BB8.c, func_L39_004F2178, func_L39_004F21B0 and func_L39_004F2240. */
typedef struct PalEncodedRecord PalEncodedRecord;
typedef struct PalDigestConfig PalDigestConfig;
typedef struct MenuCertificateStore MenuCertificateStore;
typedef struct PalItemDescriptor PalItemDescriptor;
typedef struct PalDescriptorItem PalDescriptorItem;

extern s32 func_L00_00530760(PalEncodedRecord *, u8 **);
extern s32 func_L00_00534F68(s32 (*)(PalEncodedRecord *, u8 **), PalDigestConfig *,
                             PalEncodedRecord *, u8 *, u32 *);
extern PalItemDescriptor *func_L00_0053D440(void);
extern PalItemDescriptor *func_L00_0053CD90(void);
extern PalDescriptorItem *func_L00_005421F8(MenuCertificateStore *, PalItemDescriptor *);
extern s32 func_L00_00541C78(PalDescriptorItem *, s32, const char *, s32, char **);
extern void func_L00_0051A3C8(void);
extern void func_L00_004F89C8(s32, s32, s32, const char *, s32);

s32 func_L00_0052E478(PalEncodedRecord *record, PalDigestConfig *config, u8 *output, u32 *length)
{
    return func_L00_00534F68(func_L00_00530760, config, record, output, length);
}

s32 func_L00_0052E4B0(MenuCertificateStore *store)
{
    PalDescriptorItem *lookup;

    lookup = func_L00_005421F8(store, func_L00_0053D440());
    if (lookup == NULL) {
        return 0;
    }
    func_L00_00541C78(lookup, 1, NULL, 3, NULL);

    lookup = func_L00_005421F8(store, func_L00_0053CD90());
    if (lookup == NULL) {
        return 0;
    }
    func_L00_00541C78(lookup, 2, NULL, 3, NULL);

    func_L00_0051A3C8();
    return 1;
}

s32 func_L00_0052E540(MenuCertificateStore *store, const char *file, const char *path)
{
    PalDescriptorItem *lookup;
    s32 fileResult = -1;
    s32 pathResult = -1;

    if (file != NULL) {
        lookup = func_L00_005421F8(store, func_L00_0053D440());
        if (lookup == NULL) {
            return 0;
        }
        fileResult = func_L00_00541C78(lookup, 1, file, 1, NULL);
    }
    if (path != NULL) {
        lookup = func_L00_005421F8(store, func_L00_0053CD90());
        if (lookup == NULL) {
            return 0;
        }
        pathResult = func_L00_00541C78(lookup, 2, path, 1, NULL);
    }
    if (fileResult == -1 && pathResult == -1) {
        func_L00_004F89C8(0xB, 0xE2, 0x9E, NULL, 0);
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

s32 func_L00_0052E698(s32 result, struct ChainContext *context)
{
    return result;
}
