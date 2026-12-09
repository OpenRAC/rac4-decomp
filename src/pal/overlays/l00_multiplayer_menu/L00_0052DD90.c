/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, L39_004F19E8.c, func_L39_004F1A90. */
typedef struct {
    s32 type;
    s32 *object;
} MenuCertificateRecord;

extern void func_L00_00530618(s32 *);

void func_L00_0052DD90(MenuCertificateRecord *record)
{
    if (record->type == 1) {
        func_L00_00530618(record->object);
    }
    func_L00_004FB228(record);
}
