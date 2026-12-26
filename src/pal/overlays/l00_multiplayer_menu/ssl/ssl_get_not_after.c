/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* OpenRAC/rac3-decomp references: func_L39_004DB408, func_L39_004DB470, func_L39_004DB4D8. */
#include "common.h"
#include "names/pal/levels.h"

typedef struct MenuFieldSource MenuFieldSource;

typedef struct {
    u32 value;
    s32 kind;
    s32 detail;
} MenuField;

typedef struct {
    s32 kind;
    u8 pad04[4];
    u64 value;
    s32 detail;
} MenuFieldResult;

extern s32 x509_get_not_after(u8 *);

typedef struct {
    s32 length;
    const u8 *data;
} PalStreamSpan;

typedef struct {
    u8 pad00[8];
    s32 needsEncoding;
    PalStreamSpan *encoded;
} PalStreamRecord;

extern s32 func_L00_0052D718(u8 *);
extern s32 i2d_X509_NAME(PalStreamRecord *, u8 **);

static inline s32 read_menu_field(u8 *source, MenuFieldResult *output, s32 (*get_field)(u8 *))
{
    const MenuField *field;
    s32 result = 0;

    field = (const MenuField *)(u32)get_field(source);

    if (field != NULL && output != NULL) {
        output->value = field->value;
        output->detail = field->detail;
        output->kind = field->kind;
        result = 1;
    }
    return result;
}

s32 ssl_get_not_after(MenuFieldSource *source, MenuFieldResult *output)
{
    return read_menu_field((u8 *)source, output, x509_get_not_after);
}

/* Copies the certificate's validity start into out as a borrowed value (type, length and data).
   Returns 1 if available. */
s32 ssl_get_not_before(MenuFieldSource *source, MenuFieldResult *output)
{
    return read_menu_field((u8 *)source, output, func_L00_0052D718);
}

/* Re-encodes an X.509 name and points out at its bytes with tag 0x2D. Returns 1 if available. */
s32 ssl_get_encoded_name(PalStreamRecord *record, MenuFieldResult *output)
{
    s32 result = 0;

    if (i2d_X509_NAME(record, NULL) > 0 && output != NULL && record->encoded != NULL) {
        result = 1;
        output->value = record->encoded->length;
        output->detail = (s32)record->encoded->data;
        output->kind = 0x2D;
    }
    return result;
}
