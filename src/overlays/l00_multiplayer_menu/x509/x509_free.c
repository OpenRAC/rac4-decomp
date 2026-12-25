/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_004FAD28(void *);
extern void func_005362F8(s32);
extern void func_00542440(s32);
extern s32 func_L00_004FAAF0(void *, s32, s32, void *, s32);
extern void X509_CINF_free(s32);
extern u8 x509_asn1_source_file[];
/* Drops one reference to a certificate and, when the count reaches zero, frees its info,
   signature algorithm, signature, cached name and the struct. */
void X509_free(s32 *certificate) {
    if (certificate != 0) {
        if (func_L00_004FAAF0(certificate + 5, -1, 3, x509_asn1_source_file, 0x6B) <= 0) {
            X509_CINF_free(certificate[1]);
            func_00542440(certificate[2]);
            func_005362F8(certificate[3]);
            if (certificate[6] != 0) func_004FAD28((void *)certificate[6]);
            func_004FAD28(certificate);
        }
    }
}
