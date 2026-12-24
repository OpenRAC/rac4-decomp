/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"

typedef struct { u32 f0; u32 f4; u32 f8; u32 fC; u32 f10; } Tag;
typedef struct { char c[0x40]; } Text;
typedef struct { u8 hash[0x10]; Text name; } Names;

extern char D_0019A9A0[];
extern char D_0019AAA8[];
extern char D_0019AAC8[];
extern char D_0019ABB0[];
extern char D_0019ABC8[];
extern char D_0019ABE0[];
extern void func_0011EAA0(char *file, s32 line, char *expr);
extern void *func_0011A370(void *, const void *, u32);
extern void func_01EB1B30(const void *, s32, void *);
extern s32 func_01EE1550(const void *key, s32 length);
extern s32 func_01EE1808(Tag *t, u8 *p);

/* Reads the encoded name of a certificate: keeps its digest and the text of its organisation or common name; returns the bytes read.
   The do { } while (0) round the switch gives out and kind their registers. */
u32 func_01EE2760(Names *out, u8 *p, u32 size)
{
    Tag item;
    char text[0x40];
    u32 parsed;
    u32 n;
    u32 length;
    u32 skip;
    s32 kind;

    func_01EB1B30(p, size, out);
    parsed = 0;
    if (size != 0) do {
        kind = 0;
        n = func_01EE1808(&item, p);
        p += n;
        parsed += n;
        if (item.f0 != 0x31) {
            func_0011EAA0(D_0019A9A0, 0x4C2, D_0019ABC8);
        }
        if (item.f0 == 0x31) {
            n = func_01EE1808(&item, p);
            p += n;
            parsed += n;
            if (item.f0 != 0x30) {
                func_0011EAA0(D_0019A9A0, 0x4CE, D_0019AAA8);
            }
            if (item.f0 == 0x30) {
                n = func_01EE1808(&item, p);
                p += n;
                parsed += n;
                if (item.f0 != 6) {
                    func_0011EAA0(D_0019A9A0, 0x4DE, D_0019AAC8);
                }
                if (item.f0 == 6) {
                    kind = func_01EE1550(p, item.f10);
                }
                skip = item.f10;
                p += skip;
                parsed += skip;
                n = func_01EE1808(&item, p);
                p += n;
                parsed += n;
                if (!(item.f0 == 0x13 || item.f0 == 0x16 || item.f0 == 0x14)) {
                    func_0011EAA0(D_0019A9A0, 0x4EE, D_0019ABE0);
                }
                if (item.f0 == 0x13 || item.f0 == 0x16 || item.f0 == 0x14) {
                    length = item.f10 < sizeof(text) ? item.f10 : sizeof(text) - 1;
                    func_0011A370(text, p, length);
                    text[length] = 0;
                    do {
                        switch (kind) {
                        case 0x40:
                        case 0x42:
                            out->name = *(Text *)text;
                            break;
                        case 0x41:
                        case 0x43:
                        case 0x44:
                        case 0x45:
                            break;
                        }
                    } while (0);
                }
            }
        }
        skip = item.f10;
        parsed += skip;
        p += skip;
    } while (parsed < size);
    if (parsed != size) {
        func_0011EAA0(D_0019A9A0, 0x519, D_0019ABB0);
    }
    return parsed;
}
