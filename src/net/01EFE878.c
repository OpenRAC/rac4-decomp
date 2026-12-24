/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"

typedef struct {
    char s[0x20];
    s16 end;
} Name;

typedef struct {
    s32 unk0;
    u8 pad04[0xAC];
    void *table;
    u8 padB4[0x1C];
    char first[0x100];
    char second[0x100];
    s32 f2D0;
    s32 f2D4;
} Obj;

extern void func_01EF382C(Obj *);
extern void func_01EFE768(Obj *);
extern char *func_01EE3A18(s32, char *);
extern void func_0011A9EC(char *, char *);
extern s32 func_0011A8A0(char *, char *) __attribute__((pure));
extern void func_01F0C090(char *, s32);
extern u8 D_00170858[];
extern char D_0019D9E0[];
extern char D_0019D9E8[];
extern char D_0019D9F8[];
extern Name D_0019DA00;
extern char D_0019DA28[];
extern char D_0019DA30[];
extern char D_0019DA38[];
extern char D_0019DA40[];

/* Reads a record's names and flags from its settings, reporting missing or unknown values. It is declared with a result it never sets. */
s32 func_01EFE878(Obj *obj) {
    char *v;
    char *first;
    char *second;
    char *dst;

    func_01EF382C(obj);
    obj->table = D_00170858;
    func_01EFE768(obj);
    first = func_01EE3A18(obj->unk0, D_0019D9E0);
    if (first != NULL) {
        func_0011A9EC(obj->first, first);
    } else {
        func_01F0C090(D_0019D9E8, 0x63);
    }
    second = func_01EE3A18(obj->unk0, D_0019D9F8);
    dst = obj->second;
    if (second != NULL) {
        func_0011A9EC(dst, second);
    } else {
        *(Name *)dst = D_0019DA00;
    }
    v = func_01EE3A18(obj->unk0, D_0019DA28);
    if (v != NULL) {
        if (func_0011A8A0(v, D_0019DA30) == 0 || func_0011A8A0(v, D_0019DA38) == 0) {
            if (func_0011A8A0(v, D_0019DA30) == 0) {
                obj->f2D4 = 0;
            } else {
                obj->f2D4 = 1;
            }
            obj->f2D0 = 0;
        } else if (func_0011A8A0(v, D_0019DA40) == 0) {
            obj->f2D0 = 1;
        } else {
            func_01F0C090(D_0019D9E8, 0x8A);
        }
    } else {
        func_01F0C090(D_0019D9E8, 0x90);
    }
}
