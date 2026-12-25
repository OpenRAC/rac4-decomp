/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
typedef struct { s32 type; s32 value; } Asn1Type;
void func_005362F8(s32);
void func_L00_00535898(s32);
/* Frees the content of an ASN1_TYPE according to its type and resets it to type 0 with no value. */
void asn1_type_clear(Asn1Type *value) {
    if (value != NULL && value->value != 0) {
        switch (value->type) {
        case 6:
            func_L00_00535898(value->value);
            break;
        case 2: case 3: case 4:
        case 0x10: case 0x11: case 0x12: case 0x13: case 0x14: case 0x15: case 0x16:
        case 0x17: case 0x18: case 0x19: case 0x1A: case 0x1B: case 0x1C:
        case 0x1E: case 0x102:
            func_005362F8(value->value);
            break;
        }
        value->type = 0;
        value->value = 0;
    }
}
