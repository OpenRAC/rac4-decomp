/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "network_string.h"
#include "network_diagnostic.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x30C4];
    NetworkStringTable *f30C4;
};

extern Type1 *D_0016E430;
extern char D_0019C400[];

void func_01EEFB08(s32 arg0) {
    Type1 *p;
    if (D_0016E430 == NULL) {
        func_01F0C090(D_0019C400, 0x6B4);
    }
    p = D_0016E430;
    if (p->f30C4 == 0) {
        func_01F0C090(D_0019C400, 0x6B5);
    }
    p = D_0016E430;
    func_01F0443C(p->f30C4, (const char *)arg0);
}
