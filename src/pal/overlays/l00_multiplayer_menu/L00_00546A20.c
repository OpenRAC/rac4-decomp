/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* RAC3 reference: OpenRAC/rac3-decomp func_L39_0050A710. */
#include "pal/parser_context.h"

typedef struct PalMenuSharedObject PalMenuSharedObject;
typedef struct PalEncodedValue PalEncodedValue;

typedef struct {
    s32 word00;
    PalMenuSharedObject *object;
    PalEncodedValue *value;
    s32 set;
} PalNameEntry;

extern PalNameEntry *func_L00_00536998(void);
extern s32 func_L00_005360B8(PalParserContext *, s64 *);
extern PalMenuSharedObject *func_L00_00535B80(PalMenuSharedObject **, u8 **, s64);
extern PalEncodedValue *func_L00_005522F0(PalEncodedValue **, u8 **, s64);
extern s32 func_L00_00536038(PalParserContext *);
extern void func_L00_00536348(u8 *, s32);
extern void func_L00_00536A10(PalNameEntry *);
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

PalNameEntry *func_L00_00546A20(PalNameEntry **destination, u8 **input, s64 length)
{
    PalParserContext context;
    PalNameEntry *entry = NULL;

    context.pp = input;
    context.q = *input;
    context.error = 4;
    if (destination == NULL || *destination == NULL) {
        entry = func_L00_00536998();
        if (entry == NULL) {
            context.line = 0x3E;
            goto error;
        }
    } else {
        entry = *destination;
    }
    context.p = *input;
    context.max = (length == 0) ? NULL : context.p + length;
    if (!func_L00_005360B8(&context, &length)) {
        context.line = 0x41;
        goto error;
    }
    context.q = context.p;
    if (func_L00_00535B80(&entry->object, &context.p, context.slen) == NULL) {
        context.line = 0x42;
        goto error;
    }
    context.slen -= context.p - context.q;
    context.q = context.p;
    if (func_L00_005522F0(&entry->value, &context.p, context.slen) == NULL) {
        context.line = 0x43;
        goto error;
    }
    context.slen -= context.p - context.q;
    entry->set = 0;
    if (!func_L00_00536038(&context)) {
        context.line = 0x45;
        goto error;
    }
    *input = context.p;
    if (destination != NULL) {
        *destination = entry;
    }
    return entry;

error:
    func_L00_004F84C8(13, 0xA8, context.error, 0, 0);
    func_L00_00536348(*input, context.q - *input);
    if (entry != NULL && (destination == NULL || *destination != entry)) {
        func_L00_00536A10(entry);
    }
    return NULL;
}
