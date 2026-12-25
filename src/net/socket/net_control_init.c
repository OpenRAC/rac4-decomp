/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p0[0x24]; s32 f24; char _p28[0x8]; } Type1;
extern s32 func_0012CB20(char *);
extern void kprintf(char *, ...);
extern void func_00127A08(s32);
extern s32 func_0012A538(Type1 *, s32, s32);
extern char D_001941A0[];
extern char D_001941B0[];
extern char D_001941B8[];
extern char D_001941C8[];
extern char D_001941E0[];
extern Type1 D_001AD380;
extern s32 net_control_module_id;
extern s32 D_001AD3AC;
/* Loads the network control module and binds RPC service 0x75488909, retrying until the server
   answers. Returns 0 on success or the negative load error. */
s32 net_control_init(void) {
    s32 module_id;
    char *module_path = D_001941A0;
    net_control_module_id = module_id = func_0012CB20(module_path);
    if (module_id < 0) {
        kprintf(D_001941B0, D_001941B8);
        kprintf(D_001941C8, module_path);
        D_001AD3AC = 0;
    } else {
        while (1) {
            if (func_0012A538(&D_001AD380, 0x75488909, 0) < 0) {
                kprintf(D_001941B0, D_001941B8);
                kprintf(D_001941E0);
            }
            if (D_001AD380.f24 != 0) {
                break;
            }
            func_00127A08(10000);
        }
        D_001AD3AC = 1;
    }
    return (module_id > 0) ? 0 : module_id;
}
