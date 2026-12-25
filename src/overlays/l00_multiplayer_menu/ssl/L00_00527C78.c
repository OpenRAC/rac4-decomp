/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    char pad0[0x184];
    s32 unk184;
    void *unk188;
    s32 unk18C;
    s32 unk190;
} Sub54;

typedef struct {
    char pad0[0xAC];
    s32 unkAC;
} SubB0;

typedef struct {
    char pad0[0x54];
    s32 unk54;
    char pad58[0xB0 - 0x58];
    SubB0 *unkB0;
} Obj;

extern void *crypto_malloc(unsigned int);
extern void ERR_put_error(int, int, int, int, int);
extern s32 func_L00_005061D0(s32, s32 *, s32 *);
extern s32 func_L00_0051A6E0(s32);
extern s32 func_L00_0051A6F8(s32);
extern s32 func_L00_0051A700(s32);
extern void ssl3_generate_key_block(Obj *, void *, s32);
extern void func_L00_00527D88(Obj *);

/* Resolves the session cipher and allocates the key block of a connection if it has none.
   Returns 1 on success or 0 on failure. */
s32 func_L00_00527C78(Obj *obj) {
    s32 buf[2];
    s32 size;
    void *block;

    if (((Sub54 *)obj->unk54)->unk184 != 0) {
        return 1;
    }
    if (func_L00_005061D0(obj->unkB0->unkAC, &buf[0], &buf[1]) == 0) {
        ERR_put_error(0x14, 0x9E, 0x8A, 0, 0);
        return 0;
    }
    ((Sub54 *)obj->unk54)->unk18C = buf[0];
    ((Sub54 *)obj->unk54)->unk190 = buf[1];
    size = func_L00_0051A6F8(buf[0]) + func_L00_0051A6E0(buf[1]) + func_L00_0051A700(buf[0]);
    size = size * 2 + 1;
    func_L00_00527D88(obj);
    block = crypto_malloc(size);
    if (block != 0) {
        ((Sub54 *)obj->unk54)->unk184 = size;
        ((Sub54 *)obj->unk54)->unk188 = block;
        ssl3_generate_key_block(obj, block, size);
        return 1;
    }
    ERR_put_error(0x14, 0x9E, 0x21, 0, 0);
    return 0;
}
