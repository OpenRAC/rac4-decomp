/* cflags: @ee296 -O2 -G0 */
#include "common.h"

s32 func_0012A718(void *client, s32 command, u32 mode,
                  const void *send, s32 sendSize,
                  void *receive, s32 receiveSize,
                  void (*complete)(void *), void *argument);

extern void func_001294F0(char *, ...);
extern char D_001941B0[];
extern char D_001942E8[];
extern char D_00194218[];
extern s32 D_001AD3AC;
extern s32 D_001AD380;
extern s32 D_001AD200;

/* Request operation five and return the scalar reply. */
s32 func_01E9A738(void)
{
    s32 *reply = &D_001AD200;

    if (D_001AD3AC == 0) {
        func_001294F0(D_001941B0, D_001942E8);
        func_001294F0(D_00194218);
        return -1;
    }
    func_0012A718(&D_001AD380, 5, 0, NULL, 0, reply, 4, NULL, NULL);
    return *reply;
}
