#include "common.h"
#include "names/levels.h"

// Run the shutdown steps in order and return 1.

extern void ssl_clear_algorithm_flags(void);
extern void func_L00_004FF0C8(void);
extern void func_L00_00517460(void);
extern void ssl_register_method_ranges_once(void);
extern s32 func_L00_00525B70(s32 arg0);
extern void crypto_set_random_method(s32 arg0);
extern void func_L00_005085A8(void);

/* Registers the SSL library's algorithms, method tables and random number method. Returns 1. */
s32 ssl_library_init(void) {
    ssl_clear_algorithm_flags();
    func_L00_004FF0C8();
    func_L00_00517460();
    ssl_register_method_ranges_once();
    crypto_set_random_method(func_L00_00525B70(0));
    func_L00_005085A8();
    return 1;
}
