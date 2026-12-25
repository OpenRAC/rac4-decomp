/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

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
void rt_md5_final(u8 *, HashState *);
void rt_md5_init(HashState *);
void func_01EAEA48(HashState *, const void *, u32);
void rt_sha1_final(HashState *, u8 *, u32);
void func_01EAE980(HashState *);
void libc_assert_fail(char *, s32, char *);

/* Computes the SSL 3.0 finished digest (16-byte MD5 then 20-byte SHA-1) over the handshake so
   far for the chosen sender and returns its length, 36. */
u32 ssl_finished_hash(State *link, s32 is_client, u8 *out, u32 capacity) {
    HashState md5;
    HashState sha1;
    u8 *p = out;
    md5 = link->md;
    func_01EB1C60(&md5, is_client ? D_00199EA0 : D_00199EA8, 4);
    func_01EB1C60(&md5, link->secret, 48);
    func_01EB1C60(&md5, D_00199EB0, 48);
    rt_md5_final(p, &md5);
    rt_md5_init(&md5);
    func_01EB1C60(&md5, link->secret, 48);
    func_01EB1C60(&md5, D_00199EE0, 48);
    func_01EB1C60(&md5, p, 16);
    rt_md5_final(p, &md5);
    p += 16;
    sha1 = link->sha;
    func_01EAEA48(&sha1, is_client ? D_00199EA0 : D_00199EA8, 4);
    func_01EAEA48(&sha1, link->secret, 48);
    func_01EAEA48(&sha1, D_00199EB0, 40);
    rt_sha1_final(&sha1, p, 20);
    func_01EAE980(&sha1);
    func_01EAEA48(&sha1, link->secret, 48);
    func_01EAEA48(&sha1, D_00199EE0, 40);
    func_01EAEA48(&sha1, p, 20);
    rt_sha1_final(&sha1, p, 20);
    p += 20;
    if (p - out > capacity) {
        libc_assert_fail(D_00199F28, 1193, D_0019A350);
    }
    return p - out;
}
