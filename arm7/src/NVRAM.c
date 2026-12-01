typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern int OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(int);
extern int fn_023882B0(int, int, int, int, int, u32);
extern void fn_02388384(int);
extern void fn_023883C8(int);
extern int fn_023883E0(int);
extern void fn_023883FC(int, int);
extern void fn_02388CD8(int);
/* NVRAM backup type table, 16 halfwords (coined name). */
static u16 NVRAMi_BackupTypeTable[16];
#define word_38098E4 NVRAMi_BackupTypeTable

typedef struct NvramRequest {
    u32 module;
    u32 command;
    u32 address;
    u32 length;
    void *data;
} NvramRequest;

void NVRAM_WriteEnable(void);
void NVRAM_WriteDisable(void);
u8 NVRAM_ReadStatusRegister(u8 *);
void NVRAM_ReadDataBytes(u32, u32, u8 *);
void NVRAM_ReadDataBytesAtHigherSpeed(u32, u32, u8 *);
void NVRAM_PageWrite(u32, u16, const u8 *);
void NVRAM_PageProgram(u32, u16, const u8 *);
void NVRAM_SectorErase(u32);
void NVRAM_PageErase(u32);
void NVRAM_DeepPowerDown(void);
void NVRAM_ReleaseFromDeepPowerDown(void);
void NVRAM_Init(void);
void NVRAM_AnalyzeCommand(u32);
void NVRAM_ExecuteProcess(NvramRequest *);
int NvramCheckReadyToRead(void);
int NvramCheckReadyToWrite(void);

void NVRAM_WriteEnable(void) {
    while (*(volatile u16 *)0x040001C0 & 0x80)
        fn_02388CD8(1);
    *(volatile u16 *)0x040001C0 = 0x8100;
    *(volatile u16 *)0x040001C2 = 6;
    while (*(volatile u16 *)0x040001C0 & 0x80)
        fn_02388CD8(1);
}

void NVRAM_WriteDisable(void) {
    while (*(volatile u16 *)0x040001C0 & 0x80)
        fn_02388CD8(1);
    *(volatile u16 *)0x040001C0 = 0x8100;
    *(volatile u16 *)0x040001C2 = 4;
    while (*(volatile u16 *)0x040001C0 & 0x80)
        fn_02388CD8(1);
}

u8 NVRAM_ReadStatusRegister(u8 *out) {
    while (*(volatile u16 *)0x040001C0 & 0x80)
        fn_02388CD8(1);
    *(volatile u16 *)0x040001C0 = 0x8900;
    *(volatile u16 *)0x040001C2 = 5;
    while (*(volatile u16 *)0x040001C0 & 0x80)
        fn_02388CD8(1);
    *(volatile u16 *)0x040001C0 = 0x8100;
    *(volatile u16 *)0x040001C2 = 0;
    while (*(volatile u16 *)0x040001C0 & 0x80)
        fn_02388CD8(1);
    u8 value = *(volatile u16 *)0x040001C2;
    *out = value;
    return value;
}

void NVRAM_ReadDataBytes(u32 addr, u32 len, u8 *dst) {
    if (len >= 1) {
        u16 parts[3];
        int j;
        u32 i;
        volatile u16 *ctrl = (volatile u16 *)0x040001C0;
        volatile u16 *data = (volatile u16 *)0x040001C2;
        parts[0] = (addr & 0xFF0000) >> 16;
        parts[1] = (addr & 0xFF00) >> 8;
        parts[2] = addr & 0xFF;
        while (*ctrl & 0x80)
            fn_02388CD8(1);
        *ctrl = 0x8900;
        *data = 3;
        for (j = 0; j < 3; j++) {
            while (*ctrl & 0x80)
                fn_02388CD8(1);
            *data = (u8)parts[j];
        }
        while (*ctrl & 0x80)
            fn_02388CD8(1);
        for (i = 0; i < len - 1; i++) {
            u32 byte;
            *data = 0;
            while (*ctrl & 0x80)
                fn_02388CD8(1);
            byte = *data & 0xFF;
            dst[i] = byte;
        }
        *ctrl = 0x8100;
        *data = 0;
        while (*ctrl & 0x80)
            fn_02388CD8(1);
        {
            u32 byte = *data & 0xFF;
            dst[i] = byte;
        }
    }
}

void NVRAM_ReadDataBytesAtHigherSpeed(u32 addr, u32 len, u8 *dst) {
    if (len >= 1) {
        u16 parts[3];
        int j;
        u32 i;
        volatile u16 *ctrl = (volatile u16 *)0x040001C0;
        volatile u16 *data = (volatile u16 *)0x040001C2;
        parts[0] = (addr & 0xFF0000) >> 16;
        parts[1] = (addr & 0xFF00) >> 8;
        parts[2] = addr & 0xFF;
        while (*ctrl & 0x80)
            fn_02388CD8(1);
        *ctrl = 0x8900;
        *data = 0xB;
        for (j = 0; j < 3; j++) {
            while (*ctrl & 0x80)
                fn_02388CD8(1);
            *data = (u8)parts[j];
        }
        while (*ctrl & 0x80)
            fn_02388CD8(1);
        *data = 0;
        while (*ctrl & 0x80)
            fn_02388CD8(1);
        for (i = 0; i < len - 1; i++) {
            u32 byte;
            *data = 0;
            while (*ctrl & 0x80)
                fn_02388CD8(1);
            byte = *data & 0xFF;
            dst[i] = byte;
        }
        *ctrl = 0x8100;
        *data = 0;
        while (*ctrl & 0x80)
            fn_02388CD8(1);
        {
            u32 byte = *data & 0xFF;
            dst[i] = byte;
        }
    }
}

void NVRAM_PageWrite(u32 addr, u16 len, const u8 *src) {
    if (len >= 1) {
        u16 parts[3];
        int j;
        int n;
        int i;
        volatile u16 *ctrl = (volatile u16 *)0x040001C0;
        volatile u16 *data = (volatile u16 *)0x040001C2;

        if (((addr + len - 1) >> 8) > (addr >> 8))
            len = (u16)(256 - (u8)addr);
        parts[0] = (addr & 0xFF0000) >> 16;
        parts[1] = (addr & 0xFF00) >> 8;
        parts[2] = addr & 0xFF;
        while (*ctrl & 0x80)
            fn_02388CD8(1);
        *ctrl = 0x8900;
        *data = 10;
        j = 0;
        while (j < 3) {
            while (*ctrl & 0x80)
                fn_02388CD8(1);
            *data = (u8)parts[j];
            j = j + 1;
        }
        i = 0;
        n = len - 1;
        while (i < n) {
            while (*ctrl & 0x80)
                fn_02388CD8(1);
            {
                u32 byte = src[i];
                *data = byte & 0xFF;
            }
            i = i + 1;
        }
        while (*ctrl & 0x80)
            fn_02388CD8(1);
        *ctrl = 0x8100;
        {
            u32 byte = src[i];
            *data = byte & 0xFF;
        }
        while (*ctrl & 0x80)
            fn_02388CD8(1);
    }
}

void NVRAM_PageProgram(u32 addr, u16 len, const u8 *src) {
    if (len >= 1) {
        u16 parts[3];
        int j;
        int n;
        int i;
        volatile u16 *ctrl = (volatile u16 *)0x040001C0;
        volatile u16 *data = (volatile u16 *)0x040001C2;

        if (((addr + len - 1) >> 8) > (addr >> 8))
            len = (u16)(256 - (u8)addr);
        parts[0] = (addr & 0xFF0000) >> 16;
        parts[1] = (addr & 0xFF00) >> 8;
        parts[2] = addr & 0xFF;
        while (*ctrl & 0x80)
            fn_02388CD8(1);
        *ctrl = 0x8900;
        *data = 2;
        j = 0;
        while (j < 3) {
            while (*ctrl & 0x80)
                fn_02388CD8(1);
            *data = (u8)parts[j];
            j = j + 1;
        }
        i = 0;
        n = len - 1;
        while (i < n) {
            while (*ctrl & 0x80)
                fn_02388CD8(1);
            {
                u32 byte = src[i];
                *data = byte & 0xFF;
            }
            i = i + 1;
        }
        while (*ctrl & 0x80)
            fn_02388CD8(1);
        *ctrl = 0x8100;
        {
            u32 byte = src[i];
            *data = byte & 0xFF;
        }
        while (*ctrl & 0x80)
            fn_02388CD8(1);
    }
}

void NVRAM_SectorErase(u32 addr) {
    u16 hi = (addr & 0xFF0000) >> 16;
    u16 mid = (addr & 0xFF00) >> 8;
    u16 lo = addr & 0xFF;

    while (*(volatile u16 *)0x040001C0 & 0x80)
        fn_02388CD8(1);
    *(volatile u16 *)0x040001C0 = 0x8900;
    *(volatile u16 *)0x040001C2 = 0xDB;

    while (*(volatile u16 *)0x040001C0 & 0x80)
        fn_02388CD8(1);
    *(volatile u16 *)0x040001C2 = (u8)hi;

    while (*(volatile u16 *)0x040001C0 & 0x80)
        fn_02388CD8(1);
    *(volatile u16 *)0x040001C2 = (u8)mid;

    while (*(volatile u16 *)0x040001C0 & 0x80)
        fn_02388CD8(1);
    *(volatile u16 *)0x040001C0 = 0x8100;
    *(volatile u16 *)0x040001C2 = (u8)lo;

    while (*(volatile u16 *)0x040001C0 & 0x80)
        fn_02388CD8(1);
}

void NVRAM_PageErase(u32 a1) {
    u16 hi = (u16)((a1 & 0xFF0000) >> 16);
    u32 mid = ((a1 & 0xFF00) << 8) >> 16;
    u16 lo = (u16)(a1 & 0xFF);
    volatile u16 *st;
    volatile u16 *data;
    st = (volatile u16 *)0x040001C0;
    while (*st & 0x80)
        fn_02388CD8(1);
    *st = 0x8900;
    data = (volatile u16 *)0x040001C2;
    *data = 0xD8;
    st = (volatile u16 *)0x040001C0;
    while (*st & 0x80)
        fn_02388CD8(1);
    data = (volatile u16 *)0x040001C2;
    *data = (u8)hi;
    st = (volatile u16 *)0x040001C0;
    while (*st & 0x80)
        fn_02388CD8(1);
    data = (volatile u16 *)0x040001C2;
    *data = (u8)mid;
    st = (volatile u16 *)0x040001C0;
    while (*st & 0x80)
        fn_02388CD8(1);
    *st = 0x8100;
    data = (volatile u16 *)0x040001C2;
    *data = (u8)lo;
    st = (volatile u16 *)0x040001C0;
    while (*st & 0x80)
        fn_02388CD8(1);
}

void NVRAM_DeepPowerDown(void) {
    volatile u16 *status = (volatile u16 *)0x040001C0;
    while (*status & 0x80)
        fn_02388CD8(1);
    *status = 0x8100;
    *(volatile u16 *)0x040001C2 = 0xB9;
    while (*status & 0x80)
        fn_02388CD8(1);
}

void NVRAM_ReleaseFromDeepPowerDown(void) {
    volatile u16 *status = (volatile u16 *)0x040001C0;
    while (*status & 0x80)
        fn_02388CD8(1);
    *status = 0x8100;
    *(volatile u16 *)0x040001C2 = 0xAB;
    while (*status & 0x80)
        fn_02388CD8(1);
}

void NVRAM_Init(void) {
    int i = 0;
    int zero = i;
    do {
        word_38098E4[i] = (short)zero;
        ++i;
    } while (i < 16);
}

void NVRAM_AnalyzeCommand(u32 a1) {
    u16 *table;
    u16 hw;
    u32 op;
    u32 ptr;
    int fourth;
    int fifth;

    if (a1 & 0x2000000) {
        int i = 0;
        do {
            word_38098E4[i] = 0;
            i = i + 1;
        } while (i < 16);
    }
    word_38098E4[(a1 & 0xF0000u) >> 16] = (u16)a1;
    table = word_38098E4;
    if ((a1 & 0x1000000) == 0)
        return;
    hw = table[0];
    op = ((hw & 0xFF00u) << 8) >> 16;
    switch (op) {
    case 0x22:
        ptr = ((unsigned)(hw & 0xFF) << 24)
            | ((unsigned)table[1] << 8)
            | ((unsigned)(table[2] & 0xFF00) >> 8);
        if (ptr < 0x2000000 || ptr >= 0x2400000) {
            fn_023883FC((int)op, 2);
            return;
        }
        break;
    case 0x23:
    case 0x24:
        ptr = ((u32)table[4] << 16) | table[5];
        if (ptr < 0x2000000 || ptr >= 0x2400000) {
            fn_023883FC((int)op, 2);
            return;
        }
        {
            unsigned lo8 = hw & 0xFFu;
            fourth = (int)((lo8 << 16) | table[1]);
            fifth = (int)(((u32)table[2] << 16) | table[3]);
        }
        break;
    case 0x25:
    case 0x26:
        ptr = ((u32)table[3] << 16) | table[4];
        if (ptr < 0x2000000 || ptr >= 0x2400000) {
            fn_023883FC((int)op, 2);
            return;
        }
        {
            unsigned lo8 = hw & 0xFFu;
            fourth = (int)((lo8 << 16) | table[1]);
            fifth = (int)table[2];
        }
        break;
    case 0x27:
    case 0x28: {
        unsigned lo8 = hw & 0xFFu;
        fourth = (int)((lo8 << 16) | table[1]);
        break;
    }
    default:
        break;
    }
    if (fn_023882B0(1, (int)op, 3, fourth, fifth, ptr) == 0)
        fn_023883FC((int)op, 4);
}

void NVRAM_ExecuteProcess(NvramRequest *request) {
    int irq = OS_DisableInterrupts();
    if (fn_023883E0(1) == 0) {
        OS_RestoreInterrupts(irq);
        fn_023883FC((u16)request->command, 4);
        return;
    }
    fn_023883C8(1);
    OS_RestoreInterrupts(irq);
    switch (request->command) {
    case 0x20:
        NVRAM_WriteEnable();
        break;
    case 0x21:
        NVRAM_WriteDisable();
        break;
    case 0x22:
        NVRAM_ReadStatusRegister((u8 *)request->data);
        break;
    case 0x23:
        if (NvramCheckReadyToRead() == 0) {
            fn_023883FC((u16)request->command, 3);
            fn_02388384(1);
            return;
        }
        NVRAM_ReadDataBytes(request->address, request->length, (u8 *)request->data);
        break;
    case 0x24:
        if (NvramCheckReadyToRead() == 0) {
            fn_023883FC((u16)request->command, 3);
            fn_02388384(1);
            return;
        }
        NVRAM_ReadDataBytesAtHigherSpeed(request->address, request->length, (u8 *)request->data);
        break;
    case 0x25:
        if (NvramCheckReadyToWrite() == 0) {
            fn_023883FC((u16)request->command, 3);
            fn_02388384(1);
            return;
        }
        NVRAM_PageWrite(request->address, (u16)request->length, (const u8 *)request->data);
        break;
    case 0x26:
        if (NvramCheckReadyToWrite() == 0) {
            fn_023883FC((u16)request->command, 3);
            fn_02388384(1);
            return;
        }
        NVRAM_PageProgram(request->address, (u16)request->length, (const u8 *)request->data);
        break;
    case 0x27:
        if (NvramCheckReadyToWrite() == 0) {
            fn_023883FC((u16)request->command, 3);
            fn_02388384(1);
            return;
        }
        NVRAM_SectorErase(request->address);
        break;
    case 0x28:
        if (NvramCheckReadyToWrite() == 0) {
            fn_023883FC((u16)request->command, 3);
            fn_02388384(1);
            return;
        }
        NVRAM_PageErase(request->address);
        break;
    case 0x29:
        NVRAM_DeepPowerDown();
        break;
    case 0x2A:
        NVRAM_ReleaseFromDeepPowerDown();
        break;
    default:
        fn_02388384(1);
        fn_023883FC((u16)request->command, 1);
        return;
    }
    fn_023883FC((u16)request->command, 0);
    fn_02388384(1);
}

int NvramCheckReadyToRead(void) {
    u16 value;
    NVRAM_ReadStatusRegister((u8 *)&value);
    return (value & 1) == 0;
}

int NvramCheckReadyToWrite(void) {
    u16 value;
    NVRAM_ReadStatusRegister((u8 *)&value);
    if (value & 1)
        return 0;
    return (value & 2) != 0;
}
