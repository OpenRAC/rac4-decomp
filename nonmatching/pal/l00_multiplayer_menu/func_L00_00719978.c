/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: BYTES 2/1160 (2 words differ). Follow-up tied the retained draft.
 *
 * Stopped at 11 of 16 compile checks after four consecutive source variants produced identical raw function bytes. The best file is p1.c with BYTES 2/1160 (2 words differ). Sole catalogue placement level_00:00719978. near-proof.json records the actual call addresses, all 19 successful stock relocation checks, and raw function hashes.
 *
 * The retained US-name candidate func_L00_00715B30 supplies the two scanning passes and stack layout. The PAL candidate uses the mapped overlay widget helpers, core string import signatures, the mapped byte decoder, and the native PAL color blend call with 37 frames. This preserves all bytes except the register for the LF constant and its comparison in the first scanner. At 0x1DC and 0x1E0 retail selects a1 where GCC selects v0. The branch target and delay slot already agree. Separating the CR case has no effect. Switching on the code adds 16 bytes, negating the combined condition adds 8 bytes, and introducing a local terminator pointer changes the argument and delay-slot schedule. Signedness variants for the index, decoder result and byte count and a shared named LF constant preserve the original two-byte difference. A later source formulation must alter the first scanner's live range for the terminator address without shifting the otherwise matching delay slots.
 *
 * The object constructor 7195D0 caps the line-widget count at 32 and initializes the corresponding handle tables. The setter 719730 stores the optional external string pointer and records its NUL-terminated length. This supports the inferred array sizes, but the upstream line-count population must guarantee that the two scanner passes advance only through usable encoded text. The candidate assumes that invariant when advancing beyond terminators or calling the decoder on possibly two-byte symbols.
 *
 * The declarations of the existing mapped flag dispatcher and its callback in src/overlays/shared/L00_0069CC48.c use float pointers. The call site passes integer flag masks and a set/clear condition. The PAL registration at 6A2AF8 installs 6A4960 into the dispatch table at D_00343B78. That callback uses the first argument after the object as an integer bit mask and the second as a boolean. Thus p1's integer declaration reflects the observed ABI, while the existing dispatcher owner would have to be repaired and reaudited before landing an exact caller. The two-byte mismatch and the outstanding input invariants preclude claiming an exact match.
 *
 *
 * Follow-up review
 *
 * Best verdict BYTES 2/1160, still the retained earlier p1.c. The new p7 and p8 reproduce its verdict. Deferring the terminator write until loop exit added 8 bytes. Combining the decoder width and loop increment preserved body length but changed the loop-back schedule. Factoring both scans through an inline helper added 112 bytes. Dropping the redundant write in the first scanner removed 8 bytes. Assigning the trimmed length before addressing the terminator changed three additional words. A dedicated scope for the first index and a terminator pointer confined to the taken branch left the LF temporary unchanged at +0x1DC/+0x1E0. No new exact result and no new relocation proof.
 *
 * The string setter 719730 calls 71A0E8 after saving the string length. That producer scans and normalizes line separators, can insert internal breaks, and stores the resulting line count at B6C. This connects the length and line count, but its cursor advances over a recognized separator conditionally while the renderer advances unconditionally after consuming a line. External text passed to the setter must also be writable for the producer. The required per-line separator and extent invariant remains open. The 69CC48 integer-mask dispatcher and its providers still need a shared declaration and audit, as described in the first arm's notes. Sole placement level_00:00719978.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_L00_00719978 nonmatching/pal/l00_multiplayer_menu/func_L00_00719978.c --diff
 */
#include "core_string.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x4];
    s32 f4;
    char _p8[0xC];
    s32 f14;
    char _p18[0x50];
    s32 f68;
    s32 f6C[0x40];
    char f16C[0x20][0x50];
    s32 fB6C;
    s32 fB70;
    s32 fB74;
    char *fB78;
    char fB7C[0x400];
    s32 fF7C;
};

extern char *func_0011A9EC(char *, const char *);
extern char *func_0011AFC8(char *, const char *, u32);
extern s32 func_L00_0069CC48(s32, s32, s32);
extern s32 func_L00_0069D318(s32, u32);
extern s32 func_L00_0069D408(s32, u32);
extern s32 func_L00_0069D6C0(s32, u32);
extern s32 func_00454258(u8 *, s32, s32 *);
extern u32 func_L00_005E8CF8(u32, u32, s32, s32, s32, s32);

/* Lays out the visible lines of a text box into its line widgets. */
void func_L00_00719978(Type1 *arg0) {
    char buf[0x50];
    s32 c;
    u32 color;
    s32 i;
    s32 j;
    s32 m;
    u32 k;
    u32 len2;
    u32 len;
    char *base;
    char *p;

    c = 0;
    if (arg0->f4 != 0) {
        if (arg0->fB6C - arg0->f68 < arg0->fB70) {
            arg0->fB70 = arg0->fB6C - arg0->f68;
        }
        if (arg0->fB70 < 0) {
            arg0->fB70 = 0;
        }
        color = 0x80D6CBBE;
        if (arg0->f4 == 3) {
            color = 0x80808080;
        } else if (arg0->f4 == 5) {
            color = func_L00_005E8CF8(0x80D6CBBE, 0x66A6BEFA, 0x25, 1, 0, 1);
        } else if (arg0->f4 == 6) {
            color = 0x66A6BEFA;
        }
        if (arg0->f14 != 0) {
            func_L00_0069CC48(arg0->f14, 1, 0);
        }
        for (j = 0; j < arg0->f68; j++) {
            func_L00_0069D6C0(arg0->f6C[j], 2);
        }
        if (arg0->fB6C == 0) {
            for (m = 0; m < arg0->f68; m++) {
                func_L00_0069CC48(arg0->f6C[m], 1, 0);
            }
            return;
        }
        base = arg0->fB78;
        if (base == 0) {
            base = arg0->fB7C;
        }
        p = base;
        for (i = 0; i < arg0->fB70; i++) {
            func_0011AFC8(buf, p, 0x4F);
            buf[0x4F] = 0;
            len = func_0011AB04(buf);
            for (k = 0; k < len; k++) {
                s32 n = func_00454258((u8 *)buf, k, &c);
                if (c == 1 || c == 10 || c == 13) {
                    buf[k] = 0;
                    len = k;
                    break;
                }
                k += n;
            }
            p += len;
            if ((u32)p < (u32)(base + arg0->fF7C - 1)) {
                s32 c1 = 0;
                s32 c2 = 0;
                s32 w;
                w = func_00454258((u8 *)p, 0, &c1) + 1;
                if ((u32)(p + w) < (u32)(base + arg0->fF7C - 1)) {
                    func_00454258((u8 *)p, w, &c2);
                    if ((c1 == 10 && c2 == 13) || (c1 == 13 && c2 == 10)) {
                        p++;
                    }
                }
            }
            p++;
        }
        for (i = 0; i < arg0->f68; i++) {
            func_L00_0069D408(arg0->f6C[i], color);
            if (arg0->fB70 + i < arg0->fB6C) {
                func_0011AFC8(buf, p, 0x4F);
                buf[0x4F] = 0;
                len2 = func_0011AB04(buf);
                for (k = 0; k < len2; k++) {
                    s32 n = func_00454258((u8 *)buf, k, &c);
                    if (c == 1 || c == 10 || c == 13) {
                        buf[k] = 0;
                        len2 = k;
                        break;
                    }
                    k += n;
                }
                p += len2;
                func_0011A9EC(arg0->f16C[i], buf);
                func_L00_0069D318(arg0->f6C[i], (u32)arg0->f16C[i]);
                func_L00_0069CC48(arg0->f6C[i], 1, 1);
                if ((u32)p < (u32)(base + arg0->fF7C - 1)) {
                    s32 c3 = 0;
                    s32 c4 = 0;
                    s32 w;
                    w = func_00454258((u8 *)p, 0, &c3) + 1;
                    if ((u32)(p + w) < (u32)(base + arg0->fF7C - 1)) {
                        func_00454258((u8 *)p, w, &c4);
                        if ((c3 == 10 && c4 == 13) || (c3 == 13 && c4 == 10)) {
                            p++;
                        }
                    }
                }
                p++;
            } else {
                func_L00_0069CC48(arg0->f6C[i], 1, 0);
            }
        }
    }
}
