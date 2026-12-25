/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004DEA68). */
extern void *func_L00_00540E48(void *);
extern void *func_L00_00540E50(void *);
extern void *obj_nid2sn(void *);
extern void *func_L00_0051C9C8(void *);
extern s32 func_L00_0051C290(void *, s32, void *);

/* Registers a digest under its names and, when its signature type differs, adds that type's
   names as aliases. */
s32 evp_add_digest(void *digest) {
    void *nid;
    void *name;
    void *pkey_nid;
    s32 ret;

    nid = func_L00_00540E48(digest);
    name = obj_nid2sn(nid);
    if (func_L00_0051C290(name, 1, digest) == 0) {
        return 0;
    }
    ret = func_L00_0051C290(func_L00_0051C9C8(nid), 1, digest);
    if (ret == 0) {
        return 0;
    }
    pkey_nid = func_L00_00540E50(digest);
    if (nid != pkey_nid && pkey_nid != 0) {
        if (func_L00_0051C290(obj_nid2sn(pkey_nid), 0x8001, name) == 0) {
            return 0;
        }
        ret = func_L00_0051C290(func_L00_0051C9C8(pkey_nid), 0x8001, name);
    }
    return ret;
}
