/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

s32 x509_name_cmp(s32,s32);
/* Compares the subject names of two certificates. */
s32 x509_subject_name_cmp(char *cert_a,char *cert_b) {
    return x509_name_cmp(*(s32*)(*(char**)(cert_a+4)+20),
                               *(s32*)(*(char**)(cert_b+4)+20));
}
