/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern u8 D_0049FC70[];
extern u8 D_0049FCA0[];
extern u8 D_0049FCD0[];
extern u8 D_0049FD60[];
extern u8 D_0049FD90[];
extern u8 D_0049FE80[];
extern u8 D_0049FF58[];

void *func_L00_00519EF0__pal(void)
{
    return D_0049FC70;
}

void *func_L00_0051A068(void)
{
    return D_0049FCA0;
}

void *func_L00_0051A0D8(void)
{
    return D_0049FCD0;
}

void *func_L00_0051A1E0(void)
{
    return D_0049FD60;
}

void *func_L00_0051A2B0(void)
{
    return D_0049FD90;
}

void *func_L00_0051B988__pal(void)
{
    return D_0049FE80;
}

void *func_L00_0051B9B8(void)
{
    return D_0049FF58;
}

typedef struct {
    u32 words[2];
} MenuDescriptorRecord;

typedef struct {
    u8 pad00[4];
    s32 f04;
    u8 pad08[4];
    MenuDescriptorRecord f0C;
    u8 pad14[0x18];
    MenuDescriptorRecord f2C;
    u8 pad34[0x44];
    unsigned long *f78;
} MenuDescriptor;

extern s32 func_L00_00529138(u8 *out, unsigned long *state);
extern void func_L00_0053F670(void *out, s32 format, u64 count, void *state,
                             MenuDescriptorRecord *record, s32 mode);
extern void func_L00_005215B0(void *out, s32 format, u64 count, void *state,
                             MenuDescriptorRecord *record, s32 mode);

extern s32 func_L00_0051AC18(MenuDescriptor *descriptor);
extern void func_L00_00525FD0(void *schedule, s32 size, const void *key);
extern void func_L00_00525F10(void *schedule, u64 size, void *out, const void *in);
extern void *func_0011A370(void *dest, const void *source, u32 size);

void func_L00_0051A078(MenuDescriptor *descriptor, void *out, const MenuDescriptorRecord *record)
{
    unsigned long *state = descriptor->f78;

    if (record != NULL) {
        descriptor->f0C = *record;
    }
    descriptor->f2C = descriptor->f0C;
    if (out != NULL) {
        func_L00_00529138(out, state);
    }
}

void func_L00_0051A0B8(MenuDescriptor *descriptor, s32 format, void *out, u32 count)
{
    func_L00_0053F670(out, format, count, descriptor->f78, &descriptor->f2C, descriptor->f04);
}

void func_L00_0051A1C0(MenuDescriptor *descriptor, s32 format, void *out, u32 count)
{
    func_L00_005215B0(out, format, count, descriptor->f78, &descriptor->f2C, descriptor->f04);
}

void func_L00_0051A200(MenuDescriptor *descriptor, void *dest, const void *source, u32 size)
{
    if (source != dest) {
        func_0011A370(dest, source, size);
    }
}

void func_L00_0051A220(MenuDescriptor *descriptor, const void *key)
{
    u8 *state = (u8 *)descriptor->f78;

    if (key != NULL) {
        func_0011A370(state, key, func_L00_0051AC18(descriptor));
    }
    func_L00_00525FD0(state + 0x10, func_L00_0051AC18(descriptor), state);
}

void func_L00_0051A290(MenuDescriptor *descriptor, const void *in, void *out, u32 size)
{
    func_L00_00525F10((u8 *)descriptor->f78 + 0x10, size, out, in);
}
