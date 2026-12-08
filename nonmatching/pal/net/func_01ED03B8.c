/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near draft.
 * SIZE ours 216 / disc 208.
 * The status-checked timer path adds control flow and moves the initial status before the null
 * branch. The prior shorter form passed an argument 01ED0018 does not consume. Retail compares
 * the output regardless of failure; this draft reads it only on success. A timer output
 * invariant and the native PAL thunk binding still need proof.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01ED03B8 nonmatching/pal/net/func_01ED03B8.c --diff
 */
#include "common.h"

typedef struct Type1 Sess;
typedef struct Type2 {
    char pad0[0x18];
    u32 f18;
    char pad1C[0x5C];
    u8 f78;
    char pad79[3];
    u32 f7C;
    s32 f80[2];
} Chan;

extern Chan *func_01ED2458(Sess *);
extern s32 func_01ED0488(Sess *);
extern s32 func_01ED0C50(Sess *);
extern s32 func_01ED0EA0(Sess *);
extern s32 func_01ED1188(Sess *);
extern s32 func_01EAB2A0__pal(s32 *, u32 *);
extern s32 func_01ED0018(Sess *);

// Updates the active endpoint and checks for expiration.
s32 func_01ED03B8(Sess *s, s32 update)
{
    Chan *c = func_01ED2458(s);
    s32 result;

    if (c == NULL) {
        return 0x17;
    }
    if (update) {
        if (c->f78 == 0xFF) {
            return 0;
        }
        result = func_01ED0488(s);
        if (result != 0) {
            return result;
        }
        result = func_01ED0C50(s);
        if (result != 0) {
            return result;
        }
        result = func_01ED0EA0(s);
        if (result != 0) {
            return result;
        }
        result = func_01ED1188(s);
        if (result != 0) {
            return result;
        }
    }
    if (c->f7C != 0) {
        u32 elapsed;
        if (func_01EAB2A0__pal(c->f80, &elapsed) == 0 && elapsed > c->f18) {
            func_01ED0018(s);
        }
    }
    return 0;
}
