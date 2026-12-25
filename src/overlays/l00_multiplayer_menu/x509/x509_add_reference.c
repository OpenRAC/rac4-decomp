/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39 (tier A-shape, constants differ); ported, constants fixed by hand. */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"


extern s32 func_L00_004FAAF0(void *, s32, s32, char *, s32);
extern char x509_asn1_source_file[];
/* Adds one reference to a certificate (the count at +0x14) under lock 3. */
void x509_add_reference(s32 *certificate) {
    func_L00_004FAAF0(certificate + 5, 1, 3, x509_asn1_source_file, 0x61);
}
