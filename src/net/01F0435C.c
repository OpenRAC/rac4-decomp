/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "network_string.h"
#include "network_diagnostic.h"

extern char D_0019E050[];

/* Inserts a key/value entry into table arg0 if not already present and under capacity 0x40. */
void func_01F0435C(NetworkStringTable *arg0, char *arg1, char *arg2) {
    s32 i;

    if (arg1 == NULL || arg2 == NULL) {
        func_01F0C090(D_0019E050, 0x5A);
    }
    for (i = 0; i < arg0->count; i++) {
        if (func_01F0414C(&arg0->entries[i], arg1) != 0) {
            return;
        }
    }
    if (arg0->count < 0x40) {
        func_01F041A0(&arg0->entries[arg0->count], arg1, arg2);
        arg0->count++;
    } else {
        func_01F0C090(D_0019E050, 0x75);
    }
}
