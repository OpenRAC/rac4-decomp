#include "common.h"
#include "names/levels.h"

extern s32 lib_state_init_defaults(void);
extern s32 lib_state_set_field_28(s32 arg0);
extern void func_00540298(void *);
extern void func_005402C0(void *);
extern void func_005402E8(void *);
extern void func_00540310(void *);
extern u8 dsaparams_dup[];
extern u8 func_L00_00519944[];
extern u8 dsa_size[];
extern u8 func_L00_00519974[];
extern u8 DSA_verify[];
extern u8 func_L00_00529020[];
extern u8 DSA_sign[];
extern u8 func_L00_0052A46C[];
extern u8 dsa_sign_setup[];

/* Calls six helpers with the addresses of the named blocks (some offset), then returns 1. */
s32 dsa_register_default_methods(void) {
    lib_state_init_defaults();
    lib_state_set_field_28((s32)(dsa_size));
    func_00540298(DSA_sign);
    func_005402C0(dsa_sign_setup);
    func_005402E8(DSA_verify);
    func_00540310(dsaparams_dup);
    return 1;
}
