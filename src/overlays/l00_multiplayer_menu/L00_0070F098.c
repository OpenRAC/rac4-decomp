/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"

/* Adapted from the prior local draft; share the final return through done. */
typedef struct {
    u8 pad0[8];
    s32 senderId;
    u8 padC[0xF];
    char text[0x12];
    u8 separator;
    char name[1];
} MenuResponse;
u8 D_00220B14 __attribute__((weak)) = 0;
u8 D_00220B15 __attribute__((weak)) = 0;
s32 D_00220B18 __attribute__((weak)) = 0;
s32 D_00220B1C __attribute__((weak)) = -1;
s32 D_00220B20 __attribute__((weak)) = -1;
s32 D_00220B24 __attribute__((weak)) = -1;
u8 D_00220B28 __attribute__((weak)) = 0;
extern s32 D_003B1738[];
extern char D_00220B38[];
extern char D_00220B50[];
extern char D_002233B8[8];
extern void func_L00_007106C0(void);
extern s32 func_0011D9A8(const char *, const char *, ...);
extern char *func_0011A9EC(char *, const char *);

/* Apply a response to the pending multiplayer menu request. */
s32 func_L00_0070F098(s32 event, MenuResponse *msg) {
    s32 n;
    func_L00_007106C0();
    if (event == 0 && D_00220B14 != 0 && msg->senderId == D_003B1738[0]) {
        if (func_0011D9A8(msg->text, D_00220B38, &D_00220B1C) == 1) {
            D_00220B18 = 1;
            D_00220B15 = 1;
        } else {
            n = func_0011D9A8(msg->text, D_00220B50, &D_00220B20, &D_00220B24);
            if (n != 2) {
                goto done;
            }
            D_00220B28 = 0;
            D_002233B8[0] = 0;
            if (msg->separator == ':') {
                D_00220B28 = 1;
                func_0011A9EC(D_002233B8, msg->name);
            }
            D_00220B18 = n;
            D_00220B15 = 1;
        }
        D_00220B14 = 0;
    }
done:
    return 2;
}

