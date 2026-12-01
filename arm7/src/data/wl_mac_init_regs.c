/* storage 0x023A466C (runtime 0x027D65E4): genuine macInitRegs MAC register
 * init list.  SM64DS vintage has 22 entries; newer leak forms add DTIM_PERIOD,
 * DTIM_COUNT and RESPONSE_TIMEOUT.  Consumer: wl_nic.c InitMac. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef signed char s8;

typedef struct {
    u16 adrs;
    u16 value;
} MAC_INIT_REGS;

static const MAC_INIT_REGS macInitRegs[22] = {
    { 0x0004, 0x0000 },
    { 0x0008, 0x0000 },
    { 0x000A, 0x0000 },
    { 0x0012, 0x0000 },
    { 0x0010, 0xFFFF },
    { 0x0254, 0x0000 },
    { 0x00B4, 0xFFFF },
    { 0x0080, 0x0000 },
    { 0x002A, 0x0000 },
    { 0x0028, 0x0000 },
    { 0x00E8, 0x0000 },
    { 0x00EA, 0x0000 },
    { 0x00EE, 0x0001 },
    { 0x00EC, 0x3F03 },
    { 0x01A2, 0x0001 },
    { 0x01A0, 0x0000 },
    { 0x0110, 0x0800 },
    { 0x00BC, 0x0001 },
    { 0x00D4, 0x0003 },
    { 0x00D8, 0x0004 },
    { 0x00DA, 0x0602 },
    { 0x0076, 0x0000 }
};
