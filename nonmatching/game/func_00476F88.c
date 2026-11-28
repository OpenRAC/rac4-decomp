/* Not matching yet: BYTES 82/408 (tools/try_func.py func_00476F88 --diff). Not part of the build. */
extern void func_004700B0(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern void func_004700C8(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3);
extern void *func_00476F50(void *arg0);

void func_00476F88(void *arg0, s32 arg1, s32 arg2, void *arg3) {
    void *e = arg3;
    s32 color = arg2;
    s32 sp0, sp4, sp8;
    s16 v0;
    u16 v1;
    s32 v2;

    if (!e) {
        e = func_00476F50(arg0);
        if (!e) return;
    }
    v0 = *(s16 *)((u8 *)e + 2);
    v1 = *(u16 *)((u8 *)e + 2);
    if (arg1 == v0) {
        if (arg2 == *(s32 *)((u8 *)e + 4)) return;
        if (*(s16 *)((u8 *)e + 0) < 0x14) return;
    }
    if (arg2 == 0) {
        if (arg1 == 1) {
            color = 0x800000F0;
        } else if (arg1 == 2) {
            color = 0x80F00000;
        } else if (arg1 == 3) {
            color = 0x8010A0A0;
        } else if (arg1 == 4) {
            color = 0x80F0F0F0;
        } else if (arg1 == 5) {
            color = 0x80804000;
        } else if (arg1 == 6) {
            color = 0x80808080;
        } else if (arg1 == 0) {
            color = *(s32 *)((u8 *)e + 8);
        }
    }
    v2 = v1 << 16;
    if (arg1 == 0) {
        if (v1 != 0) {
            sp8 = *(u8 *)((u8 *)e + 0xA);
            sp4 = *(u8 *)((u8 *)e + 9);
            sp0 = *(u8 *)((u8 *)e + 8);
            func_004700B0(arg0, sp0, sp4, sp8);
            *(s32 *)((u8 *)e + 4) = color;
            goto done;
        }
    } else if (v2 != 0) {
        *(s32 *)((u8 *)e + 4) = color;
        goto done;
    }
    func_004700C8(arg0, &sp0, &sp4, &sp8);
    *(s32 *)((u8 *)e + 8) = (*(u8 *)((u8 *)arg0 + 0x23) << 24) |
                            (sp8 << 16) | (sp4 << 8) | sp0;
    *(s32 *)((u8 *)e + 4) = color;
done:
    *(s16 *)((u8 *)e + 2) = arg1;
    *(s16 *)((u8 *)e + 0) = 0;
}
