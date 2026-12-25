/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "net_address.h"
#include "names/net.h"

typedef struct { u8 b[8]; } Type1;
extern s32 func_01EA7D98();
extern s32 func_01EA8C08(u8 *out, Type1 value);
extern s32 is_decimal_digit(s32 arg0);
extern void *func_01F07FE4(void);
extern s32 func_01F0808C(void *, u8 *, u8 *);
extern s32 func_01F0833C(void *, u8 *, u8 *);
extern void assert_fail(char *arg0, s32 arg1);
extern char D_0019C8C0[];

/* Turns a name or numeric string into an 8-byte id, using the name cache or an immediate lookup,
   and stores it in the object at 0x88. Sets *done when done; returns the address of the record
   at 0x80, or 0. */
void *func_01EF4F40(u8 *request, u8 *name, s32 name_length, s32 *done) {
    u8 id[8];
    u8 out[0x20];
    Type1 copy;
    s32 r;

    *done = 0;
    if (name == 0 || name_length == 0) {
        *(s32 *)request = 3;
    }
    if (*(s32 *)request != 0) {
        return 0;
    }
    if (is_decimal_digit(*(s8 *)name) != 0) {
        if (func_01EA8C68(id, name) != 0) {
            assert_fail(D_0019C8C0, 0x74);
        }
        *done = 1;
    } else if (func_01F0833C(func_01F07FE4(), name, id) != 0) {
        *done = 1;
    } else {
        r = func_01EA7D98(name, id);
        copy = *(Type1 *)id;
        func_01EA8C08(out, copy);
        if (r != 0) {
            return 0;
        }
        func_01F0808C(func_01F07FE4(), name, id);
        *done = 1;
    }
    *(u64 *)(request + 0x88) = *(u64 *)id;
    return request + 0x80;
}
