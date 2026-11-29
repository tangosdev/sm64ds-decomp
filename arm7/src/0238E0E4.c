typedef unsigned char u8;
typedef unsigned int u32;

extern u8 dat_27D6A84[];
extern u32 fn_0238E0BC(u32 rssi);

typedef struct WmspWork {
    u8 padding[0x1614];
    u8 rssiList[16];
} WmspWork;

u32 fn_0238E0E4(void) {
    int i;
    u32 sum = 0;
    for (i = 0; i < 16; i++) {
        sum += ((WmspWork *)dat_27D6A84)->rssiList[i];
    }
    return fn_0238E0BC(sum >> 4);
}
