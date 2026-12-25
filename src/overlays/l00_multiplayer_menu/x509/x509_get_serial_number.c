/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u32 f0;
    s32 f4;
    s32 f8;
} PalMenuReadout;

typedef struct {
    s32 f0;
    u8 pad04[4];
    u64 f8;
    s32 f10;
} PalMenuReadoutOutput;

typedef struct {
    void *encodedValue;
    PalMenuReadout *value;
    u8 pad08[4];
    s32 f0C;
} PalMenuReadoutSlot;

typedef struct {
    u8 pad00[4];
    PalMenuReadoutSlot *slot;
} PalMenuReadoutOwner;

/* Returns the serial number of a certificate. */
PalMenuReadout *x509_get_serial_number(PalMenuReadoutOwner *cert)
{
    return cert->slot->value;
}

s32 func_L00_00517598(PalMenuReadoutOwner *object, PalMenuReadoutOutput *out);

extern s64 func_L00_00535A38(void *encodedValue);

s32 func_L00_0052D9A0(PalMenuReadoutOwner *object);

s64 func_L00_0052DBF8(PalMenuReadoutOwner *object);
