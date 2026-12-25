/* cflags: @ee296 -O2 -G0 -Wa,-mips4 */
#include "pal/net_transfer_field.h"
#include "names/net.h"

/* Returns whether two field values differ: any difference in mode 1, otherwise more than the
   field's threshold. Handles integers, floats, doubles and 2 or 3 component vectors (compared by
   distance). */
s32 net_field_has_changed(NetField *field, u8 *a, u8 *b)
{
    if (!field)
        return 0;
    if (!a)
        return 0;
    if (!b)
        return 0;
    switch (field->type) {
    case 0: {
        s32 first = *(s8 *)a;
        s32 second = *(s8 *)b;
        s32 delta = first - second;
        s8 distance;
        distance = delta < 0 ? second - first : delta;
        if (field->mode == 1)
            return distance != 0;
        return distance > (s8)field->comparison.threshold;
    }
    case 1: {
        s32 first = *(u8 *)a;
        s32 second = *(u8 *)b;
        s32 delta = first - second;
        u8 distance = delta;
        if (delta < 0)
            distance = second - first;
        if (field->mode == 1)
            return distance != 0;
        return distance > (u8)field->comparison.threshold;
    }
    case 2: {
        s32 first = *(s16 *)a;
        s32 second = *(s16 *)b;
        s32 delta = first - second;
        s16 distance;
        distance = delta < 0 ? second - first : delta;
        if (field->mode == 1)
            return distance != 0;
        return distance > (s16)field->comparison.threshold;
    }
    case 3: {
        s32 first = *(u16 *)a;
        s32 second = *(u16 *)b;
        s32 delta = (s16)(first - second);
        u16 distance = delta < 0 ? -delta : delta;
        if (field->mode == 1)
            return distance != 0;
        return distance > (u16)field->comparison.threshold;
    }
    case 4: {
        s32 delta = *(s32 *)a - *(s32 *)b;
        s32 distance;

        if (delta < 0)
            delta = *(s32 *)b - *(s32 *)a;
        distance = delta;
        if (field->mode == 1)
            return distance != 0;
        return distance > (s32)field->comparison.threshold;
    }
    case 5: {
        s32 delta = *(u32 *)a - *(u32 *)b;
        u32 distance;
        if (delta < 0)
            distance = *(u32 *)b - *(u32 *)a;
        else
            distance = delta;
        if (field->mode == 1)
            return distance != 0;
        return distance > (u32)field->comparison.threshold;
    }
    case 6: {
        float delta = *(float *)a - *(float *)b;
        float distance;

        if (delta < 0)
            delta = -delta;
        distance = delta;
        if (field->mode == 1)
            return distance != 0;
        return distance > (float)field->comparison.threshold;
    }
    case 7: {
        double d = *(double *)a - *(double *)b;
        if (d < 0.0)
            d = 0.0 - d;
        if (field->mode == 1)
            return d != 0.0;
        return d > field->comparison.threshold;
    }
    case 8: {
        s32 x = ((s16 *)a)[0] - ((s16 *)b)[0];
        s32 y = ((s16 *)a)[1] - ((s16 *)b)[1];
        return !(x * x + y * y <= field->comparison.threshold * field->comparison.threshold);
    }
    case 9: {
        s32 x = ((s16 *)a)[0] - ((s16 *)b)[0];
        s32 y = ((s16 *)a)[1] - ((s16 *)b)[1];
        s32 z = ((s16 *)a)[2] - ((s16 *)b)[2];
        return !(x * x + y * y + z * z <= field->comparison.threshold * field->comparison.threshold);
    }
    case 10: {
        s32 x = ((s32 *)a)[0] - ((s32 *)b)[0];
        s32 y = ((s32 *)a)[1] - ((s32 *)b)[1];
        return !(x * x + y * y <= field->comparison.threshold * field->comparison.threshold);
    }
    case 11: {
        s32 x = ((s32 *)a)[0] - ((s32 *)b)[0];
        s32 y = ((s32 *)a)[1] - ((s32 *)b)[1];
        s32 z = ((s32 *)a)[2] - ((s32 *)b)[2];
        return !(x * x + y * y + z * z <= field->comparison.threshold * field->comparison.threshold);
    }
    case 12: {
        float x = ((float *)a)[0] - ((float *)b)[0];
        float y = ((float *)a)[1] - ((float *)b)[1];
        return !(x * x + y * y <= field->comparison.threshold * field->comparison.threshold);
    }
    case 13: {
        float x = ((float *)a)[0] - ((float *)b)[0];
        float y = ((float *)a)[1] - ((float *)b)[1];
        float z = ((float *)a)[2] - ((float *)b)[2];
        return !(x * x + y * y + z * z <= field->comparison.threshold * field->comparison.threshold);
    }
    case 14: {
        double x = ((double *)a)[0] - ((double *)b)[0];
        double sum = x * x;
        double y = ((double *)a)[1] - ((double *)b)[1];
        return !(sum + y * y <= field->comparison.threshold * field->comparison.threshold);
    }
    case 15: {
        double x = ((double *)a)[0] - ((double *)b)[0];
        double sum = x * x;
        double y = ((double *)a)[1] - ((double *)b)[1];
        double two = sum + y * y;
        double z = ((double *)a)[2] - ((double *)b)[2];
        return !(two + z * z <= field->comparison.threshold * field->comparison.threshold);
    }
    }
    return 0;
}
