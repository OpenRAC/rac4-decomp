/* Not matching yet: BYTES 2/176 (tools/try_func.py func_01F09FFC --diff). Not part of the build. */
/* Uses the shared registry entries; two conditional branches remain. The setter interface still needs shared provider reconciliation. */
/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-schedule-insns */
#include "common.h"

#include "net_registry.h"
#include "network_diagnostic.h"
void func_01F09D00(RegistryEntry *arg0, const char *arg1, const char *arg2);
s32 func_01F09EFC(char *arg0);


extern char D_0019E5C0[];

void func_01F09FFC(RegistryEntry *arg0, const char *arg1, const char *arg2) {
    RegistryEntry *var_s0;
    s32 var_s2;

    var_s0 = arg0;
    if ((arg1 == 0) || (arg2 == 0))
        func_01F0C090((char *)D_0019E5C0, 0x8F);
    var_s2 = 0;
    for (;;) {
        func_01F09CAC(var_s0, arg1);
        if (func_01F09EFC((char *)var_s0) != 0) {
            func_01F09D00(var_s0, arg1, arg2);
            break;
        }
        if (++var_s2 >= 5) {
            func_01F0C090((char *)D_0019E5C0, 0xA5);
            break;
        }
        var_s0++;
    }
}
