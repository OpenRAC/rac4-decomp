/* cflags: @ee296 -Os -G0 -mno-split-addresses -falign-loops=1 */
#include "network_string.h"
#include "network_diagnostic.h"

extern char D_0019E050[];

char *func_01F0443C(NetworkStringTable *arg0, const char *arg1)
{
    NetworkStringPair *p;
    s32 i;

    if (arg0->count >= 0x41)
        func_01F0C090(D_0019E050, 0x7D);
    if (arg1 == 0)
        func_01F0C090(D_0019E050, 0x7E);

    i = 0;
    if (arg0->count > 0) {
        p = arg0->entries;
        do {
            if (func_01F0414C(p, arg1) != 0)
                return func_01F0410C(p);
            i++;
            p++;
        } while (i < arg0->count);
    }
    return 0;
}
