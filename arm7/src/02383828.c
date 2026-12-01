unsigned fn_02383828(void) {
    static unsigned int u = 0x12345678;
    unsigned value = u * 0x19660D + 0x3C6EF35F;
    u = value;
    return (unsigned short)(value >> 16);
}
