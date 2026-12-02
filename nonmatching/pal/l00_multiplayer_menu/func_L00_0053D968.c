/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 328 / disc 324. The two type decoders and ownership-sensitive cleanup are recovered. The reuse path and conditional branches differ.
 * Compare with tools/check_func.py --version pal func_L00_0053D968; use the retail span (324 bytes) if the catalogue joins entries.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_0053D968
 * nonmatching/pal/l00_multiplayer_menu/func_L00_0053D968.c --diff. */
/* The current stock PAL catalogue comparison reports BYTES 151/328 (54 words differ). */
#include "common.h"

typedef struct {
    s32 type;
    s32 sourceType;
    s32 f08;
    void *payload;
} PalDecodedRecord;

extern PalDecodedRecord *func_L00_0051CEB0(void);
extern s32 func_L00_0051CF60(s32);
extern void func_L00_0051D000(s32);
extern void *func_L00_005418F8(void **, s32 *, s32);
extern void *func_L00_0053D5B0(void *, u8 **, s64);
extern void func_L00_004F89C8(s32, s32, s32, s32, s32);

PalDecodedRecord *func_L00_0053D968(s32 sourceType, PalDecodedRecord **result, u8 **input, s64 length)
{
    PalDecodedRecord *record;
    if (result == NULL || (record = *result) == NULL) {
        record = func_L00_0051CEB0();
        if (record == NULL) {
            func_L00_004F89C8(0xD, 0x9C, 0x806, 0, 0);
            return NULL;
        }
    }
    record->sourceType = sourceType;
    record->type = func_L00_0051CF60(sourceType);
    if (record->type == 6) {
        record->payload = func_L00_005418F8(NULL, (s32 *)input, length);
    } else if (record->type == 0x74) {
        record->payload = func_L00_0053D5B0(NULL, input, length);
    } else {
        func_L00_004F89C8(0xD, 0x9C, 0x8F, 0, 0);
        goto fail;
    }
    if (record->payload == NULL) {
        func_L00_004F89C8(0xD, 0x9C, 0x80D, 0, 0);
        goto fail;
    }
    if (result != NULL) {
        *result = record;
    }
    return record;

fail:
    if (result == NULL || *result != record) {
        func_L00_0051D000((s32)record);
    }
    return NULL;
}
