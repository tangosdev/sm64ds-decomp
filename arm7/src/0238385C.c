typedef signed char s8;

static const s8 SinTable[33] = {
    0, 6, 12, 19, 25, 31, 37, 43, 49, 54, 60, 65,
    71, 76, 81, 85, 90, 94, 98, 102, 106, 109, 112, 115,
    117, 120, 122, 123, 125, 126, 126, 127, 127
};



int fn_0238385C(int index) {
    int value;
    if (index < 0x20)
        return SinTable[index];
    if (index < 0x40)
        return SinTable[0x40 - index];
    if (index < 0x60) {
        value = -SinTable[index - 0x40];
        return (signed char)value;
    }
    index -= 0x60;
    value = -SinTable[0x20 - index];
    return (signed char)value;
}
