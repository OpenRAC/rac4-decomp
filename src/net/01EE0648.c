/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { u32 words[24]; } HashState;
typedef struct {
    u8 pad[0xE0];
    u8 secret[48];
    u8 gap[0x40];
    HashState sha;
    HashState md;
} State;

extern u8 D_00199EA0[], D_00199EA8[], D_00199EB0[], D_00199EE0[];
extern char D_00199F28[], D_0019A350[];
void func_01EB1C60(HashState *, const void *, u32);
void func_01EB1DC0(u8 *, HashState *);
void func_01EB1C20(HashState *);
void func_01EAEA48(HashState *, const void *, u32);
void func_01EAEBE0(HashState *, u8 *, u32);
void func_01EAE980(HashState *);
void func_0011EAA0(char *, s32, char *);

u32 func_01EE0648(State *s, s32 side, u8 *out, u32 capacity) {
    HashState md;
    HashState sha;
    u8 *p = out;
    md = s->md;
    func_01EB1C60(&md, side ? D_00199EA0 : D_00199EA8, 4);
    func_01EB1C60(&md, s->secret, 48);
    func_01EB1C60(&md, D_00199EB0, 48);
    func_01EB1DC0(p, &md);
    func_01EB1C20(&md);
    func_01EB1C60(&md, s->secret, 48);
    func_01EB1C60(&md, D_00199EE0, 48);
    func_01EB1C60(&md, p, 16);
    func_01EB1DC0(p, &md);
    p += 16;
    sha = s->sha;
    func_01EAEA48(&sha, side ? D_00199EA0 : D_00199EA8, 4);
    func_01EAEA48(&sha, s->secret, 48);
    func_01EAEA48(&sha, D_00199EB0, 40);
    func_01EAEBE0(&sha, p, 20);
    func_01EAE980(&sha);
    func_01EAEA48(&sha, s->secret, 48);
    func_01EAEA48(&sha, D_00199EE0, 40);
    func_01EAEA48(&sha, p, 20);
    func_01EAEBE0(&sha, p, 20);
    p += 20;
    if (p - out > capacity) {
        func_0011EAA0(D_00199F28, 1193, D_0019A350);
    }
    return p - out;
}
