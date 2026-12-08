/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 212 / disc 216.
 *
 * Best near: p6.c, SIZE 212/216 at main 00404B10. The alternate branch zeros a record header
 * while the other branch stores its own address. Each looks up the shifted selector and
 * forwards the three outputs with the appropriate bounds, then invokes the two core calls.
 *
 * Rebasing the computed header address in p6 prevented the lower bound from being kept in an
 * additional saved register. The resulting frame agrees at 0x30. Register ordering differs in
 * the prologue. Retail branches to compute the alternate header address, then performs a
 * likely branch with a zero store in the slot. The compiler emits movn for the header
 * selection and schedules the store or argument setup differently. Making the lookup a common
 * call reduced duplicated C but retained too many saved registers. The official EE296 compiler
 * rejected -fno-if-conversion in p7. The eight checks are exhausted.
 *
 * The caller-provided base and span must identify valid writable records. The selector lookup
 * at 00404BE8 sets all three output slots on both paths. The downstream providers have full
 * extents, use the four primary and two extra argument registers and ignore no argument shown
 * in the retail caller. The dispatchers' return values are not consumed here. Confirm precise
 * provider return declarations before production landing.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_00404B10__pal nonmatching/pal/game/func_00404B10.c --diff
 */
extern void func_00404BE8(u32, u32 *, s32 *, const u32 **);
extern void func_004053C8(u32, u32, u32, u32, s32, const u32 *);
extern void func_00404CA0(u32, u32, u32, u32, s32, const u32 *);
extern void func_00126E20(s32);

/* Prepare the record and dispatch according to the low selector bit. */
void func_00404B10__pal(u32 base, u32 first, u32 second, u32 selector)
{
    u32 span = first ^ second;
    u32 alternate = selector & 1;
    u32 *record = (u32 *)(base - 0x14);

    u32 offset;
    s32 limit;
    const u32 *entries;

    if (alternate) {
        record = (u32 *)((u32)record - span);
    }

    if (!alternate) {
        *record = (u32)record;
        func_00404BE8(selector >> 1, &offset, &limit, &entries);
        func_004053C8(base, base + span, base - offset, second, limit, entries);
    } else {
        *record = 0;
        func_00404BE8(selector >> 1, &offset, &limit, &entries);
        func_00404CA0(base - span, base, base - span - offset, second, limit, entries);
    }
    func_00126E20(0);
    func_00126E20(2);
}
