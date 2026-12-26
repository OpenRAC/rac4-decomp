#include "common.h"
#include "names/levels.h"

// Run the shutdown steps in order and return 1.

extern void ssl_clear_algorithm_flags(void);
extern void ssl_register_algorithms(void);
extern void ssl_register_x509_methods(void);
extern void ssl_register_method_ranges_once(void);
extern s32 crypto_random_default(s32 arg0);
extern void crypto_set_random_method(s32 arg0);
extern void ssl_register_time_methods(void);

/* Registers the SSL library's algorithms, method tables and random number method. Returns 1. */
s32 ssl_library_init(void) {
    ssl_clear_algorithm_flags();
    ssl_register_algorithms();
    ssl_register_x509_methods();
    ssl_register_method_ranges_once();
    crypto_set_random_method(crypto_random_default(0));
    ssl_register_time_methods();
    return 1;
}
