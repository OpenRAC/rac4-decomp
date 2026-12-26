#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 str_cert_pem[];

/* Returns the address of the static table at `str_cert_pem`. */
u32 x509_get_default_cert_file(void) {
    return (u32)str_cert_pem;
}
