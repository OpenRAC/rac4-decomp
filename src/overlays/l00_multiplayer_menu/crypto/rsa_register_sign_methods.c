#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

void rsa_set_sign_method(void *);
void rsa_set_sign_octet_string_method(void *);
void rsa_set_verify_method(void *);
void rsa_set_verify_octet_string_method(void *);
extern u8 rsa_sign_octet_string_callback[];
extern u8 rsa_verify_octet_string_callback[];
extern u8 rsa_sign_callback[];
extern u8 rsa_verify_callback[];

/* from rac3-decomp's func_L39_004EA3C8 */
s32 rsa_register_sign_methods(void) {
    rsa_set_sign_method(rsa_sign_callback);
    rsa_set_verify_method(rsa_verify_callback);
    rsa_set_sign_octet_string_method(rsa_sign_octet_string_callback);
    rsa_set_verify_octet_string_method(rsa_verify_octet_string_callback);
    return 1;
}
