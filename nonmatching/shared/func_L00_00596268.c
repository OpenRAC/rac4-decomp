/* Not matching yet: BYTES 6/140 (tools/try_func.py func_L00_00596268 --diff). Not part of the build. */
extern void func_L00_0059A0B0(void);
extern void func_L00_00607228(u8 *entry);
extern void func_L00_00607710(void);
extern void func_L00_00676090(void);
extern s32 D_0021E730;
extern u8 *D_00343E78[];

// Run one handler, or for each of the 10 slots call func_L00_00607228 on its 0x2F00 entry, then finish.
void func_L00_00596268(void) {
    s32 i;
    u8 **p;
    u8 *e;
    if (D_0021E730 != 0) {
        func_L00_00607710();
    } else {
        p = D_00343E78;
        e = *p;
        for (i = 0; i < 10; i++) {
            p++;
            if (e != 0) {
                e = *(u8 **)(e + 0x2F00);
                if (e != 0) {
                    func_L00_00607228(e);
                }
            }
            e = *p;
        }
    }
    func_L00_00676090();
    func_L00_0059A0B0();
}
