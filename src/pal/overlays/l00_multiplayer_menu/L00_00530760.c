/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/parser_context.h"
#include "pal/l00_hash_table.h"

typedef struct Type1 EncodedBits;
typedef struct {
    u8 pad00[0x14];
    void *f14;
} PalEncodedData;

typedef struct {
    void *f00;
    PalEncodedData *f04;
    s32 *f08;
    EncodedBits *f0C;
    u8 pad10[8];
    void *f18;
} PalEncodedRecord;

extern void *func_L00_00530560(void);
extern void func_L00_00530618(s32 *);
extern s32 func_L00_00536038(PalParserContext *);
extern s32 func_L00_005360B8(PalParserContext *, s64 *);
extern void func_L00_00536348(u8 *, s32);
extern void *func_L00_0052EBF8(PalEncodedData **, u8 **, s64);
extern void *func_L00_005421E0(s32 **, u8 **, s64);
extern void *func_L00_00534998(EncodedBits **, u8 **, s64);
extern void *func_L00_00508B10(void *, s32, s32);
extern void func_L00_004F89C8(s32, s32, s32, s32, s32);

extern s32 func_L00_0052E950(s32 *, u8 **);
extern s32 func_L00_00542110(s32 *, s32 *);
extern s32 func_L00_00534888(EncodedBits *, u8 **);
extern s32 func_L00_00535FB0(s32, s32, s32);
extern void func_L00_00535E08(u8 **, s32, s32, s32, s32);

s32 func_L00_00530760(PalEncodedRecord *object, u8 **output)
{
    u8 *cursor;
    s32 length;
    s32 result;

    if (object == NULL) {
        return 0;
    }
    length = func_L00_0052E950((s32 *)object->f04, NULL);
    length += func_L00_00542110(object->f08, NULL);
    length += func_L00_00534888(object->f0C, NULL);
    result = func_L00_00535FB0(1, length, 0x10);
    if (output == NULL) {
        return result;
    }
    cursor = *output;
    func_L00_00535E08(&cursor, 1, length, 0x10, 0);
    func_L00_0052E950((s32 *)object->f04, &cursor);
    func_L00_00542110(object->f08, (s32 *)&cursor);
    func_L00_00534888(object->f0C, &cursor);
    *output = cursor;
    return result;
}

PalEncodedRecord *func_L00_00530840(PalEncodedRecord **result, u8 **input, s64 length)
{
    PalParserContext context;
    PalEncodedRecord *record;

    context.pp = input;
    context.q = *input;
    context.error = 4;
    if (result != NULL && *result != NULL) {
        record = *result;
    } else if ((record = func_L00_00530560()) == NULL) {
        context.line = 0x3D;
        goto error;
    }
    context.p = *input;
    context.max = length == 0 ? NULL : context.p + length;
    if (!func_L00_005360B8(&context, &length)) {
        context.line = 0x40;
        goto error;
    }
    context.q = context.p;
    if (func_L00_0052EBF8(&record->f04, &context.p, context.slen) == NULL) {
        context.line = 0x41;
        goto error;
    }
    context.slen -= context.p - context.q;
    context.q = context.p;
    if (func_L00_005421E0(&record->f08, &context.p, context.slen) == NULL) {
        context.line = 0x42;
        goto error;
    }
    context.slen -= context.p - context.q;
    context.q = context.p;
    if (func_L00_00534998(&record->f0C, &context.p, context.slen) == NULL) {
        context.line = 0x43;
        goto error;
    }
    context.slen -= context.p - context.q;
    if (record->f18 != NULL) {
        func_L00_004FB228(record->f18);
    }
    record->f18 = func_L00_00508B10(record->f04->f14, 0, 0);
    if (!func_L00_00536038(&context)) {
        context.line = 0x48;
        goto error;
    }
    *input = context.p;
    if (result != NULL) {
        *result = record;
    }
    return record;

error:
    func_L00_004F89C8(0xD, 0x9F, context.error, 0, 0);
    func_L00_00536348(*input, context.q - *input);
    if (record != NULL && (result == NULL || *result != record)) {
        func_L00_00530618((s32 *)record);
    }
    return NULL;
}
