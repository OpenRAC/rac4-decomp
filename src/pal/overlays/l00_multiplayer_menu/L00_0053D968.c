/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_00501658. */
#include "common.h"

typedef struct {
    s32 type;
    s32 sourceType;
    s32 f08;
    void *payload;
} PalDecodedRecord;

extern PalDecodedRecord *func_L00_0051D3B0(void);
extern s32 func_L00_0051D460(s32);
extern void func_L00_0051D500(PalDecodedRecord *);
extern void *func_L00_00541DF8(void **, u8 **, s64);
extern void *func_L00_0053DAB0(void **, u8 **, s64);
extern void func_L00_004F89C8(s32, s32, s32, s32, s32);

PalDecodedRecord *func_L00_0053D968(s32 sourceType, PalDecodedRecord **output, u8 **input, s64 length)
{
    PalDecodedRecord *record;
    void *payload;

    if (output != NULL && *output != NULL) {
        record = *output;
    } else {
        record = func_L00_0051D3B0();
        if (record == NULL) {
            func_L00_004F89C8(0xD, 0x9C, 0x806, 0, 0);
            return NULL;
        }
    }
    record->sourceType = sourceType;
    record->type = func_L00_0051D460(sourceType);
    switch (record->type) {
    case 6:
        payload = func_L00_00541DF8(NULL, input, length);
        record->payload = payload;
        break;
    case 0x74:
        payload = func_L00_0053DAB0(NULL, input, length);
        record->payload = payload;
        break;
    default:
        func_L00_004F89C8(0xD, 0x9C, 0x8F, 0, 0);
        goto failed;
    }
    if (payload == NULL) {
        func_L00_004F89C8(0xD, 0x9C, 0x80D, 0, 0);
        goto failed;
    }
    if (output != NULL) {
        *output = record;
    }
    return record;

failed:
    if (output == NULL || *output != record) {
        func_L00_0051D500(record);
    }
    return NULL;
}
