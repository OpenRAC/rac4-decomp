    s32 year, month, day, hour, minute, second;
    s32 base;

    func_0011D9A8(text, "%02d%02d%02d%02d%02d%02d", &year, &month, &day, &hour, &minute, &second);
    value->day = 367 * year;
    value->day -= 7 * (year + (month + 9) / 12) / 4;
    value->day += 275 * month / 9;
    base = day + 2451513;
    value->day += base;
    if (year >= 70)
        value->day -= 36525;
    if (hour >= 12) {
        value->day++;
        hour -= 12;
    } else {
        hour += 12;
    }
    value->seconds = (hour * 60 + minute) * 60 + second;
    return result;
