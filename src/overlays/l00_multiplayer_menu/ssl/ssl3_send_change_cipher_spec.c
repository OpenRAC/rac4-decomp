#include "common.h"
#include "names/levels.h"

// When in state arg1, flag the buffer, set +0x40, move to state state_b and clear +0x44; then call func_L00_00505F80(arg0, 0x14).

typedef struct Type2 {
    char _p0[0x4];
    u8 *f4;
} Type2;

typedef struct Type1 {
    char _p0[0x30];
    s32 f30;
    char _p34[0x3C - 0x34];
    Type2 *f3C;
    s32 f40;
    s32 f44;
} Type1;

extern void func_L00_00505F80(Type1 *arg0, s32 arg1);

/* In state A, builds the one-byte ChangeCipherSpec record and moves to state B; then writes it. */
void ssl3_send_change_cipher_spec(Type1 *ssl, s32 state_a, s32 state_b) {
    if (ssl->f30 == state_a) {
        *ssl->f3C->f4 = 1;
        ssl->f40 = 1;
        ssl->f30 = state_b;
        ssl->f44 = 0;
    }
    func_L00_00505F80(ssl, 0x14);
}
