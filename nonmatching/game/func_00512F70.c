/* Not matching yet: BYTES 13/168 (tools/try_func.py func_00512F70 --diff). Not part of the build. */
/* cflags: -fno-strength-reduce -fno-sched-interblock */
extern char *func_00453EB0(int);
extern void func_004E1AE8(s32 a0);

/* For the nine slots at +0x2D30, release each one whose object matches its owner (default +0x2EF0). */
void func_00512F70(u8 *arg0) {
    s32 id;
    s32 *p;
    s32 i;
    s16 key;
    char *obj;

    p = (s32 *)(arg0 + 0x2D30);
    for (i = 0; i < 9; i++, p++) {
        id = p[9];
        key = p[0];
        if (id == 0) {
            id = *(s32 *)(arg0 + 0x2EF0);
        }
        obj = func_00453EB0(key);
        if (obj != 0 && id == *(s32 *)(obj + 0x1C) && *(u8 *)(obj + 0x10) != 0) {
            func_004E1AE8(p[0]);
            p[0] = -1;
        }
    }
}
