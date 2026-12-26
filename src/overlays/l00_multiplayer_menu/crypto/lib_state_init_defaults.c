#include "common.h"
#include "names/levels.h"

typedef struct CryptoLibState {
    u8 pad[0x20];
    u8 *f20;
    void (*dsa_free_hook)(void);
    s32 f28;
    s32 f2C;
    s32 f30;
    s32 f34;
    s32 f38;
} CryptoLibState;
extern u8 D_00547EC8[];
extern void func_00547F20(void);
extern CryptoLibState *crypto_lib_state_get(void);

/* from rac3-decomp's func_L39_00504410 */
s32 lib_state_init_defaults(void) {
    CryptoLibState *p = crypto_lib_state_get();
    p->f20 = D_00547EC8;
    p->dsa_free_hook = func_00547F20;
    p->f28 = 0;
    p->f2C = 0;
    p->f30 = 0;
    p->f34 = 0;
    p->f38 = 0;
    return 1;
}
