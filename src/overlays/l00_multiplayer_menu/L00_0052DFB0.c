/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, L39_004F1BB8.c, PAL's func_L39_004F2178, PAL's func_L39_004F21B0 and PAL's func_L39_004F2240. */
typedef struct PalEncodedRecord PalEncodedRecord;
typedef struct PalDigestConfig PalDigestConfig;
typedef struct MenuCertificateStore MenuCertificateStore;
typedef struct PalItemDescriptor PalItemDescriptor;
typedef struct PalDescriptorItem PalDescriptorItem;

extern s32 func_L00_00530260(PalEncodedRecord *, u8 **);
extern PalItemDescriptor *func_L00_0053CF40(void);
extern PalItemDescriptor *func_L00_0053C890(void);
extern PalDescriptorItem *func_L00_00541CF8(MenuCertificateStore *, PalItemDescriptor *);
extern s32 func_L00_00541C78(PalDescriptorItem *, s32, const char *, s32, char **);
extern void func_L00_00519EC8(void);
extern void func_L00_004F84C8(s32, s32, s32, const char *, s32);

s32 func_L00_0052DFB0(MenuCertificateStore *store)
{
    PalDescriptorItem *lookup;

    lookup = func_L00_00541CF8(store, func_L00_0053CF40());
    if (lookup == NULL) {
        return 0;
    }
    func_L00_00541C78(lookup, 1, NULL, 3, NULL);

    lookup = func_L00_00541CF8(store, func_L00_0053C890());
    if (lookup == NULL) {
        return 0;
    }
    func_L00_00541C78(lookup, 2, NULL, 3, NULL);

    func_L00_00519EC8();
    return 1;
}

struct ChainContext;
