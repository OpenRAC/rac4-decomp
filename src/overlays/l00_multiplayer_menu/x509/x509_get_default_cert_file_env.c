#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u8 str_ssl_cert_file[];

/* Returns the address of the static table at `str_ssl_cert_file`. */
u32 x509_get_default_cert_file_env(void) {
    return (u32)str_ssl_cert_file;
}
