/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
/* SIZE 416/428. Sets up the record, forwards the fixed-size input, then releases both allocated objects through a common cleanup path. The compiler emits a shorter frame and different return branches.
 * Reproduce with tools/check_func.py --version pal func_L00_00534BD8 on this file. */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_00534BD8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00534BD8.c --diff. */
#include "pal/menu_record_validation.h"

typedef struct PalRecordObject PalRecordObject;
typedef struct Type2 Type2;
typedef struct Type3 Type3;

typedef struct {
    u8 bytes[8];
} RecordSeed;

typedef struct {
    const void *data;
    u32 length;
} RecordInput;

extern const RecordSeed D_L00_004AFDD0;
extern s32 func_L00_00534378(s32 *);
extern s32 func_L00_00534E40(void **);
extern s32 func_003FD478(Node **);
extern s32 func_003FD588(s32, s32 (*)(s32 *), s32);
extern void func_003FD538(Node **);
extern void func_003FF788(PalRecordObject **);
extern s32 func_L00_005331D0(PalRecordObject **);
extern s32 func_L00_005332A0(void *, s32 (*)(void **), s32);
extern s32 func_L00_00532FA8(Node *, Type2 *, Type3 **, s32);
extern s32 func_L00_00533038(Node *, void *, s32 *, s32, const void *, s32, Node *, s32);
extern s32 func_L00_00533118(Node *, void *, s32 *, s32, Node *, s32);

s32 func_L00_00534BD8(const void *input, u32 length, const void *metadata, u32 metadataLength, u8 *output, u32 capacity, s32 *written)
{
    RecordSeed seed = D_L00_004AFDD0;
    RecordInput arguments;
    s32 produced, remaining;
    Node *node = NULL;
    PalRecordObject *record = NULL;
    s32 status;

    goto initialize;

process:
    status = func_L00_005332A0(record, func_L00_00534E40, (s32)&arguments);
    if (status != 0) {
        goto cleanup;
    }
    status = func_L00_00532FA8(node, (Type2 *)record, (Type3 **)&seed, 0);
    if (status != 0) {
        goto cleanup;
    }
    status = func_L00_00533038(node, output, &produced, capacity, input, 0x80, NULL, 0);
    if (status != 0) {
        goto cleanup;
    }
    status = func_L00_00533118(node, output + produced, &remaining, capacity - produced, NULL, 0);
    if (status == 0) {
        *written = produced + remaining;
    }
    goto cleanup;

initialize:
    status = -1;
    if (length != 0x80 || capacity < 0x80) {
        goto cleanup;
    }
    arguments.data = metadata;
    arguments.length = metadataLength;
    status = func_003FD478(&node);
    if (status != 0) {
        goto cleanup;
    }
    status = func_003FD588((s32)node, func_L00_00534378, 0);
    if (status != 0) {
        goto cleanup;
    }
    status = func_L00_005331D0(&record);
    if (status == 0) {
        goto process;
    }

cleanup:
    if (status != 0) {
        status = -1;
    }
    func_003FD538(&node);
    func_003FF788(&record);
    return status;
}
