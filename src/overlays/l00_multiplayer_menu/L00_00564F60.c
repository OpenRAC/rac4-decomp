/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_L00_00532AA8(void *, void *, void *, void *);
extern s32 func_L00_00532B38(void *, void *, void *, void *, void *, void *, void *, void *);
extern s32 func_L00_00532C18(void *, void *, void *, void *, void *, void *);
extern s32 func_003FF720(void *);
extern void func_003FF788(s32 *);
extern s32 func_L00_00532DA0(void *, s32 (*)(void *), s32);
typedef struct A_00564F60 {
    s32 a;
    s32 b;
} A_00564F60;
extern A_00564F60 D_004B0FF0;
extern s32 func_003FD478(void **);
extern s32 func_003FD588(void *, s32 (*)(void **), s32);
extern void func_003FD538(void **);
extern s32 D_00543E78(void **);
extern s32 D_00544940(void **);

/* Runs a buffer of len bytes through a cipher set up on the spot and returns the byte count in *outlen: new crypto handle, new object keyed with the 8 bytes (a2, a3), one update call and one final call. Only bits == 0x80 and len >= 0x80 are accepted; the 0x80 byte result goes to out.
 * Returns 0, or -1 on any failure. The handle and object are always freed. */
s32 func_L00_00564F60(void *out, s32 key_bits, s32 key_lo, s32 key_hi, void *data, u32 data_len, u32 *outlen)
{
    A_00564F60 algorithm;
    A_00564F60 key;
    u32 update_len;
    u32 final_len;
    void *handle;
    void *key_obj;
    s32 err;

    algorithm = D_004B0FF0;
    handle = 0;
    key_obj = 0;
    do {
        err = -1;
        if (key_bits != 0x80) {
            break;
        }
        if (data_len < 0x80) {
            break;
        }
        key.b = key_hi;
        key.a = key_lo;
        err = func_003FD478(&handle);
        if (err != 0) {
            break;
        }
        err = func_003FD588(handle, D_00543E78, 0);
        if (err != 0) {
            break;
        }
        err = func_003FF720((void *)&key_obj);
        if (err != 0) {
            break;
        }
        err = func_L00_00532DA0(key_obj, (void *)D_00544940, (s32)&key);
        if (err != 0) {
            break;
        }
        err = func_L00_00532AA8(handle, key_obj, &algorithm, 0);
        if (err != 0) {
            break;
        }
        err = func_L00_00532B38(handle, data, &update_len, (void *)data_len, out, (void *)0x80, 0, 0);
        if (err != 0) {
            break;
        }
        err = func_L00_00532C18(handle, (u8 *)data + update_len, &final_len, (void *)(data_len - update_len), 0, 0);
        if (err != 0) {
            break;
        }
        *outlen = update_len + final_len;
    } while (0);
    if (err != 0) {
        err = -1;
    }
    func_003FD538(&handle);
    func_003FF788((void *)&key_obj);
    return err;
}
