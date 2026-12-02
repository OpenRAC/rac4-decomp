/* cflags: @ee296 -O2 -G0 */
/* SIZE ours 428 / disc 488. The two routines share one reconstructed preparation flow. Their retail bodies differ only in four label addresses and the final validation call. Stack and descriptor initialization differ from the compiler output.
 * Reproduce with tools/check_func.py --version pal func_L00_0055C2D0.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_0055C2D0
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0055C2D0.c --diff. */
#include "pal/menu_record_validation.h"

typedef struct PalRecordObject PalRecordObject;
typedef struct {
    u32 f0;
    u32 f4;
} PalNamePair;
typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} PalNameTriple;

typedef struct {
    const void *data;
    s32 length;
} PalDescriptorInput;

typedef struct {
    s32 tag;
    const void *value;
} PalDescriptorArgument;

typedef s32 (*PalRecordBuild)(Node *, PalRecordObject *, PalNameTriple *, s32);

extern const PalNamePair D_L00_004B0D08, D_L00_004B0D10, D_L00_004B0D18;
extern const PalNamePair D_L00_004B0D30, D_L00_004B0D38, D_L00_004B0D40;
extern const PalNameTriple D_L00_004B0D20, D_L00_004B0D48;
extern u8 D_L00_004A99D0[];
extern s32 func_L00_005331D0(PalRecordObject **);
extern s32 func_L00_005332A0(void *, s32 (*)(void **), s32);
extern s32 func_L00_005335C0(void **);
extern s32 func_003FD478(Node **);
extern s32 func_003F81A0(void *, const void *);
extern s32 func_L00_00530BA0(s32 *);
extern s32 func_003FD588(s32, s32 (*)(s32 *), s32);
extern s32 func_L00_00532D80(Node *, PalRecordObject *, PalNameTriple *, s32);
extern s32 func_L00_00532FA8(Node *, PalRecordObject *, PalNameTriple *, s32);
extern void func_003FF788(PalRecordObject **);

static inline s32 prepareRecord(const void *input, const void *parameters, s32 length, Node **result,
                               const PalNamePair *firstName, const PalNamePair *secondName,
                               const PalNamePair *thirdName, const PalNameTriple *format, PalRecordBuild build)
{
    PalNamePair first = *firstName;
    PalNamePair second = *secondName;
    PalNamePair third = *thirdName;
    PalNameTriple descriptor = *format;
    PalDescriptorInput inputInfo;
    PalDescriptorInput parameterInfo;
    PalDescriptorArgument arguments[3];
    s32 tag;
    PalRecordObject *parsed = NULL;
    Node *node = NULL;
    s32 status;

    status = func_L00_005331D0(&parsed);
    if (status == 0) {
        inputInfo.length = length;
        inputInfo.data = input;
        status = func_L00_005332A0(parsed, func_L00_005335C0, (s32)&inputInfo);
        if (status == 0) {
            status = func_003FD478(&node);
            if (status == 0) {
                parameterInfo.data = parameters;
                parameterInfo.length = 16;
                tag = 0x14;
                arguments[0].tag = func_003F81A0(D_L00_004A99D0, &first);
                arguments[0].value = &tag;
                arguments[1].tag = func_003F81A0(D_L00_004A99D0, &second);
                arguments[1].value = &parameterInfo;
                arguments[2].tag = func_003F81A0(D_L00_004A99D0, &third);
                arguments[2].value = NULL;
                status = func_003FD588((s32)node, func_L00_00530BA0, (s32)arguments);
                if (status == 0) {
                    status = build(node, parsed, &descriptor, 0);
                }
            }
        }
    }
    func_003FF788(&parsed);
    *result = node;
    return status;
}

s32 func_L00_0055C2D0(const void *input, const void *parameters, s32 length, Node **result)
{
    return prepareRecord(input, parameters, length, result, &D_L00_004B0D08, &D_L00_004B0D10,
                         &D_L00_004B0D18, &D_L00_004B0D20, func_L00_00532D80);
}
