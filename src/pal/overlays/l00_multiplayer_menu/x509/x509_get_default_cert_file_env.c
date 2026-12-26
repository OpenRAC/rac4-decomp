#include "common.h"
#include "names/pal/levels.h"

extern u8 D_004B0680[];

void *x509_get_default_cert_file_env(void) {
    return D_004B0680;
}
