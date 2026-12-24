/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* A record that releases its object when its type is 1. */
typedef struct {
    s32 type;
    s32 *object;
} MenuCertificateRecord;

extern void func_L00_00530618(s32 *);
extern void func_L00_004FAD28(MenuCertificateRecord *);

/* Releases the record's object if it has one of type 1, then the record. */
void func_L00_0052D890(MenuCertificateRecord *record)
{
    if (record->type == 1) {
        func_L00_00530618(record->object);
    }
    func_L00_004FAD28(record);
}
