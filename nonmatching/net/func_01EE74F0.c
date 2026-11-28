/* Not matching yet: BYTES 2/304 (tools/try_func.py func_01EE74F0 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G8 -fno-gcse -mno-split-addresses -falign-loops=1 -falign-jumps=1 */
typedef struct Elem Elem;
typedef struct VTable VTable;

struct VTable {
    char pad[0x18];
    void (*func_18)(Elem *, s32);
    int pad1;
    s32 (*func_20)(Elem *);
    int pad3;
    s32 (*func_28)(Elem *);
};

struct Elem {
    char pad[0xB0];
    VTable *vt;
};

extern void *func_01EE98D8(void *arg0, s32 arg1);
extern void func_01F0C090(char *arg0, s32 arg1);
extern u8 D_0019B460[];

void func_01EE74F0(void *arg0)
{
    s32 i = 0;
    Elem *found = 0;
    s32 flag = 0;

    for (; i < 0x100; i++) {
        Elem *e;

        if (func_01EE98D8(arg0, i) == 0) {
            break;
        }
        e = func_01EE98D8(arg0, i);
        if (e->vt->func_20(e) != 0) {
            flag = 1;
        } else {
            e = func_01EE98D8(arg0, i);
            if (e->vt->func_28(e) != 0 && found == 0) {
                found = func_01EE98D8(arg0, i);
            } else if (flag != 0) {
                e = func_01EE98D8(arg0, i);
                if (e->vt->func_20(e) != 0) {
                    func_01F0C090(D_0019B460, 0x488);
                }
            }
        }
    }

    if (found != 0 && flag == 0) {
        found->vt->func_18(found, 1);
    }
}
