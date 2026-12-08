/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/* Not matched: PAL SCES_532.85.
 * Exact, but only with func_01EEF9B4 and func_01EEF8A4 called with an argument.
 * It passes the session pointer to func_01EEF9B4 and func_01EEF8A4, which src/pal/net/01EEF9B4.c
 * and src/net/01EEF8A4.c define (void), so it stays out of src/ until those definitions are reconciled.
 * Reproduce: python3 tools/check_func.py --version pal func_01EEEE20 nonmatching/pal/net/func_01EEEE20.c --diff
 */
#include "common.h"

typedef struct Obj Obj;
typedef struct {
    u8 pad0[0x20];
    void (*f20)(Obj *, s32);
} ObjVtable;
struct Obj {
    ObjVtable *vtable;
};

typedef struct {
    u8 pad0[0x84];
    s32 f84;
    u8 pad88[0xA4 - 0x88];
    char *fA4;
    char *fA8;
    Obj *fAC;
    u8 padB0[0x30C4 - 0xB0];
    u8 *f30C4;
    u8 *f30C8;
    s32 f30CC;
    u8 pad30D0[0x30D8 - 0x30D0];
    s32 f30D8;
} Session;

extern void func_01EE6304(char *);
extern void func_01EE62AC(char *);
extern void func_01EE6254(char *);
extern void func_01EE676C(void *arg0);
extern s32 func_01EE5BD0(char *arg0, s32 arg1);
extern void func_01EEF9B4();
extern void func_01F044F4(u8 *p);
extern s32 func_01EEE13C(void);
extern s32 func_01EF0550(s32 object, s32 pointer_word);
extern void func_01F0A128(u8 *p);
extern void func_01F087F8(s32 arg0, s32 arg1);
extern void *func_01EEFEB8(s32 a0);
extern void func_01EF0378();
extern s32 func_01EF2CC4(void);
extern void func_01EF2D10();
extern void func_01EEF8A4();
extern void func_01EF0B14(s32 a, s32 b);
extern void func_01F0C090(char *arg0, s32 arg1);
extern void *D_0016E4B0;
extern char D_0019C480[];

/* Shuts a session down: closes its links and handlers, releases its buffers, then the module pointer */
void func_01EEEE20(Session *s)
{
    s32 session;

    func_01EE6304(s->fA4);
    func_01EE62AC(s->fA4);
    func_01EE6254(s->fA4);
    if (s->fA4 != NULL) {
        func_01EE676C(s->fA4);
        if (s->fA4 != NULL)
            func_01EE5BD0(s->fA4, 3);
        s->fA4 = NULL;
    }
    if (s->fA8 != NULL) {
        func_01EE676C(s->fA8);
        if (s->fA8 != NULL)
            func_01EE5BD0(s->fA8, 3);
        s->fA8 = NULL;
    }
    func_01EEF9B4(s);
    func_01F044F4(s->f30C4);
    func_01EF0550(func_01EEE13C(), (s32)s->f30C4);
    if (s->f30CC != 0) {
        if (s->f30C8 != NULL) {
            func_01F0A128(s->f30C8);
            func_01EF0550(func_01EEE13C(), (s32)s->f30C8);
            s->f30C8 = NULL;
        }
        func_01F087F8((s32)s->fAC, 0);
        if (s->fAC != NULL)
            s->fAC->vtable->f20(s->fAC, 3);
        s->fAC = NULL;
    }
    func_01EF0378(func_01EEFEB8(s->f84));
    func_01EF2D10(func_01EF2CC4());
    func_01EEF8A4(s);
    if (s->f30D8 != 0)
        func_01EF0B14(s->f30D8, 3);
    if (D_0016E4B0 == NULL)
        func_01F0C090(D_0019C480, 0x2C8);
    session = func_01EEE13C();
    if (session == 0)
        func_01F0C090(D_0019C480, 0x2CA);
    func_01EF0550(session, (s32)D_0016E4B0);
    D_0016E4B0 = NULL;
}
