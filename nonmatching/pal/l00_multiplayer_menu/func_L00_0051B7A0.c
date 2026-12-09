/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* SIZE ours 444 / disc 456. A callback references 0051B7A8, eight bytes after
 * the catalogue start. The body matches at the referenced entry after trimming
 * trailing alignment fill.
 * venv/Scripts/python.exe -B tools/check_func.py --version pal func_L00_0051B7A0 nonmatching/pal/l00_multiplayer_menu/func_L00_0051B7A0.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[0xC];
    s32 fC;
} MenuPart;

typedef struct {
    u8 pad00[0xC];
    MenuPart *parts[3];
} MenuParts;

typedef struct {
    u32 count;
    s32 kind;
    void *buffer;
    u8 pad0C[0x14];
} Work;

extern u32 func_L00_00538468(MenuPart *);
extern s32 func_L00_005364B0(s32, u32, s32);
extern void func_L00_00536308(u8 **, s32, u32, s32, s32);
extern void *func_L00_004FB1D8(s32);
extern void func_L00_004FB228(void *);
extern void func_L00_004F89C8(s32, s32, s32, const char *, s32);
extern u32 func_L00_00538BD0(MenuPart *, void *);
extern void func_L00_00535650(Work *, u8 **);

s32 func_L00_0051B7A0(MenuParts *source, u8 **output)
{
    MenuPart *parts[3];
    Work work;
    u8 *destination;
    MenuPart **part;
    u32 total = 0;
    u32 maximum = 0;
    s32 result = -1;
    s32 capacity;
    s32 mask;
    u32 i;

    if (source == NULL) {
        return 0;
    }
    mask = 0x102;
    parts[0] = source->parts[0];
    parts[1] = source->parts[1];
    parts[2] = source->parts[2];
    part = parts;
    do {
        if (*part != NULL) {
            u32 size = func_L00_00538468(*part);
            u32 units = size != 0 ? (size >> 3) + 1 : 0;
            s32 flags = 2;

            if (maximum < units) {
                maximum = units;
            }
            if ((*part)->fC != 0) {
                flags = mask;
            }
            total += func_L00_005364B0(0, units, flags);
        }
        part++;
    } while (part < parts + 3);
    capacity = func_L00_005364B0(1, total, 0x10);
    if (output == NULL) {
        return capacity;
    }

    destination = *output;
    func_L00_00536308(&destination, 1, total, 0x10, 0);
    work.kind = 2;
    work.buffer = func_L00_004FB1D8(maximum + 4);
    if (work.buffer == NULL) {
        func_L00_004F89C8(13, 0xB2, 0x21, NULL, 0);
    } else {
        for (i = 0; i < 3; i++) {
            if (parts[i] != NULL) {
                work.count = func_L00_00538BD0(parts[i], work.buffer);
                func_L00_00535650(&work, &destination);
            }
        }
        func_L00_004FB228(work.buffer);
        result = capacity;
    }
    *output = destination;
    return result;
}
