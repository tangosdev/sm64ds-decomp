/* CARD SPI backup access (ARM7).
 * Prototype translation unit assembled in mwccarm's reverse emission order. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

#define TRUE 1
#define FALSE 0

#define REG_VCOUNT       (*(volatile u16 *)0x04000006)
#define REG_CARD_SPI_CNT (*(volatile u16 *)0x040001A0)
#define REG_CARD_SPI_DATA (*(volatile u16 *)0x040001A2)

#define CARD_RESULT_FAILURE 1
#define CARD_RESULT_TIMEOUT 4

typedef struct CardSpiParam {
    u32 addr_width;  /* +0x00: current device's command address width */
    u32 count;       /* +0x04: bytes left before deselect */
    const u8 *src;   /* +0x08 */
    u8 *dst;         /* +0x0c */
    u32 verified;    /* +0x10 */
} CardSpiParam;

typedef struct CardBackupType {
    u32 type;                /* +0x00 */
    u32 total_size;          /* +0x04 */
    u32 sector_size;         /* +0x08 */
    u16 page_size;           /* +0x0c */
    u16 addr_width;          /* +0x0e */
    u32 program_page;        /* +0x10 */
    u32 write_page;          /* +0x14 */
    u32 write_page_total;    /* +0x18 */
    u32 erase_page;          /* +0x1c */
    u32 erase_sector;        /* +0x20 */
    u32 erase_sector_total;  /* +0x24 */
} CardBackupType;

typedef struct CardSpiTimer {
    u16 vcount;
    u16 padding;
    s32 remaining;
} CardSpiTimer;

typedef struct CardCommandArg {
    s32 result;
} CardCommandArg;

typedef struct CardCommon {
    CardCommandArg *cmd;
} CardCommon;

extern CardCommon dat_038087A0;
extern const CardBackupType *dword_3808D80;
extern CardSpiParam dat_03808D84;
static const u8 card_write_enable_command = 0x06;
static const u8 card_read_status_command = 0x05;

static const CardBackupType cardi_backup_type_table[4] = {
    { 0x901, 0x200, 0x200, 0x10, 0x1, 0x4F, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0xD01, 0x2000, 0x2000, 0x20, 0x2, 0x4F, 0x0, 0x0, 0x0, 0x0, 0x0 },
    { 0x1202, 0x40000, 0x10000, 0x100, 0x3, 0x4F, 0x18A, 0x1270, 0x13498, 0x13498, 0x1270 },
    { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 }
};

extern void OS_SpinWait(unsigned int);

#define cardi_common dat_038087A0
#define cardi_backup_type dword_3808D80
#define cardi_param dat_03808D84
#define CARD_WRITE_ENABLE_COMMAND (&card_write_enable_command)


const CardBackupType *CARDi_FindBackupType(u32 type);
int CARDi_CheckSpiTimer(CardSpiTimer *timer);
int CARDi_CommandCheckBusy(void);
void CARDi_CommandBegin(u32 count);
void CARDi_CommandEnd(s32 initial, s32 limit);
void CARDi_WaitPrevCommand(void);
void CARDi_CommArray(const void *src, void *dst, u32 size, void (*core)(CardSpiParam *));
void CARDi_CommReadCore(CardSpiParam *param);
void CARDi_CommWriteCore(CardSpiParam *param);
void CARDi_CommVerifyCore(CardSpiParam *param);
void CARDi_WriteEnable(void);
void CARDi_SendSpiAddressingCommand(u32 address, u32 command);
void CARDi_IdentifyBackupCore(u32 type);
void CARDi_ReadBackupCore(u32 address, void *dst, u32 size);
void CARDi_ProgramBackupCore(u32 address, const void *src, u32 size);
void CARDi_WriteBackupCore(u32 address, const void *src, u32 size);
void CARDi_VerifyBackupCore(u32 address, const void *src, u32 size);
void CARDi_EraseBackupSectorCore(u32 address);

/* 0x02387C98: find the static backup-device description for a type. */
const CardBackupType *CARDi_FindBackupType(u32 type)
{
    const CardBackupType *p;

    for (p = cardi_backup_type_table; ; p++) {
        if (p->type == type)
            return p;
        if (p->type == 0)
            return 0;
    }
}

/* 0x02387C40: count down in scanlines, accounting for VCOUNT wraparound. */
int CARDi_CheckSpiTimer(CardSpiTimer *timer)
{
    u16 now = REG_VCOUNT;
    u16 prev = timer->vcount;
    int diff = now - prev;

    if (diff != 0) {
        timer->vcount = now;
        timer->remaining -= diff;
        if (diff < 0)
            timer->remaining -= 0x107;
    }
    return timer->remaining > 0;
}

/* 0x02387BD4: read the backup status register and test its busy bit. */
int CARDi_CommandCheckBusy(void)
{
    u8 status;

    CARDi_CommandBegin(2);
    CARDi_CommArray(&card_read_status_command, 0, 1, CARDi_CommWriteCore);
    CARDi_CommArray(0, &status, 1, CARDi_CommReadCore);
    CARDi_CommandEnd(0, 0);
    return (status & 1) == 0;
}

/* 0x02387BC4 */
void CARDi_CommandBegin(u32 count)
{
    cardi_param.count = count;
}

/* 0x02387AE4: wait for the SPI backup device, then publish a timeout. */
void CARDi_CommandEnd(s32 initial, s32 limit)
{
    int ready = 1;

    if (initial + limit != 0) {
        if (initial != 0) {
            CardSpiTimer timer;

            timer.vcount = REG_VCOUNT;
            timer.remaining = initial;
            while (CARDi_CheckSpiTimer(&timer))
                OS_SpinWait(0);
        }
        if (limit != 0) {
            CardSpiTimer timer;

            timer.vcount = REG_VCOUNT;
            timer.remaining = limit - initial;
            ready = 0;
            while (ready == 0 && CARDi_CheckSpiTimer(&timer)) {
                OS_SpinWait(0);
                ready = CARDi_CommandCheckBusy();
            }
        } else {
            ready = CARDi_CommandCheckBusy();
        }
    }
    if (ready == 0)
        cardi_common.cmd->result = CARD_RESULT_TIMEOUT;
}

/* 0x02387ACC */
void CARDi_WaitPrevCommand(void)
{
    CARDi_CommandEnd(0, 0x316);
}

/* 0x02387A30: run one byte at a time through the card SPI registers. */
void CARDi_CommArray(const void *src, void *dst, u32 size, void (*core)(CardSpiParam *))
{
    CardSpiParam *p = &cardi_param;

    p->src = (const u8 *)src;
    p->dst = (u8 *)dst;
    REG_CARD_SPI_CNT = 0xA040;
    while (size != 0) {
        if (--p->count == 0)
            REG_CARD_SPI_CNT = 0xA000;
        while (REG_CARD_SPI_CNT & 0x80) {
        }
        core(p);
        size--;
    }
    if (p->count == 0)
        REG_CARD_SPI_CNT = 0;
}

/* 0x023879E8 */
void CARDi_CommReadCore(CardSpiParam *param)
{
    REG_CARD_SPI_DATA = 0;
    while (REG_CARD_SPI_CNT & 0x80) {
    }
    *param->dst = (u8)REG_CARD_SPI_DATA;
    param->dst++;
}

/* 0x02387998 */
void CARDi_CommWriteCore(CardSpiParam *param)
{
    volatile u16 discard;

    REG_CARD_SPI_DATA = *param->src;
    param->src++;
    while (REG_CARD_SPI_CNT & 0x80) {
    }
    discard = REG_CARD_SPI_DATA;
}

/* 0x0238792C */
void CARDi_CommVerifyCore(CardSpiParam *param)
{
    REG_CARD_SPI_DATA = 0;
    while (REG_CARD_SPI_CNT & 0x80) {
    }
    if ((u8)REG_CARD_SPI_DATA != *param->src) {
        param->verified = FALSE;
        if (param->count > 1)
            param->count = 1;
    }
    param->src++;
}

/* 0x023878E8 */
void CARDi_WriteEnable(void)
{
    CARDi_CommandBegin(1);
    CARDi_CommArray(CARD_WRITE_ENABLE_COMMAND, 0, 1, CARDi_CommWriteCore);
    CARDi_CommandEnd(0, 0);
}

/* 0x02387840: pack the backup address in the device-specific command width. */
void CARDi_SendSpiAddressingCommand(u32 address, u32 command)
{
    u32 packed;
    u32 width = cardi_param.addr_width;

    switch (width) {
    case 1:
        packed = command | ((address >> 5) & 8) | ((address & 0xff) << 8);
        break;
    case 2:
        packed = command | (address & 0xff00) | ((address & 0xff) << 16);
        break;
    case 3:
        packed = command | ((address >> 8) & 0xff00) | ((address & 0xff00) << 8) | ((address & 0xff) << 24);
        break;
    }
    CARDi_CommArray(&packed, 0, width + 1, CARDi_CommWriteCore);
}

/* 0x0238780C: select a device from the static backup table. */
void CARDi_IdentifyBackupCore(u32 type)
{
    const CardBackupType *backup = CARDi_FindBackupType(type);

    cardi_backup_type = backup;
    cardi_param.addr_width = backup->addr_width;
}

/* 0x023877A4 */
void CARDi_ReadBackupCore(u32 address, void *dst, u32 size)
{
    CARDi_WaitPrevCommand();
    CARDi_WriteEnable();
    CARDi_CommandBegin(cardi_param.addr_width + 1 + size);
    CARDi_SendSpiAddressingCommand(address, 3);
    CARDi_CommArray(0, dst, size, CARDi_CommReadCore);
    CARDi_CommandEnd(0, 0);
}

/* 0x023876D0 */
void CARDi_ProgramBackupCore(u32 address, const void *src, u32 size)
{
    u32 page = cardi_backup_type->page_size;
    u32 chunk;
    u32 mask;

    CARDi_WaitPrevCommand();
    mask = page - 1;
    while (size != 0) {
        chunk = page - (address & mask);
        if (chunk > size)
            chunk = size;
        CARDi_WriteEnable();
        CARDi_CommandBegin(cardi_param.addr_width + 1 + chunk);
        CARDi_SendSpiAddressingCommand(address, 2);
        CARDi_CommArray(src, 0, chunk, CARDi_CommWriteCore);
        CARDi_CommandEnd(cardi_backup_type->program_page, 0);
        if (cardi_common.cmd->result != 0)
            break;
        src = (const u8 *)src + chunk;
        address += chunk;
        size -= chunk;
    }
}

/* 0x023875FC */
void CARDi_WriteBackupCore(u32 address, const void *src, u32 size)
{
    u32 page = cardi_backup_type->page_size;
    u32 chunk;
    u32 mask;

    CARDi_WaitPrevCommand();
    mask = page - 1;
    while (size != 0) {
        chunk = page - (address & mask);
        if (chunk > size)
            chunk = size;
        CARDi_WriteEnable();
        CARDi_CommandBegin(cardi_param.addr_width + 1 + chunk);
        CARDi_SendSpiAddressingCommand(address, 10);
        CARDi_CommArray(src, 0, chunk, CARDi_CommWriteCore);
        CARDi_CommandEnd(cardi_backup_type->write_page, cardi_backup_type->write_page_total);
        if (cardi_common.cmd->result != 0)
            break;
        src = (const u8 *)src + chunk;
        address += chunk;
        size -= chunk;
    }
}

/* 0x0238755C */
void CARDi_VerifyBackupCore(u32 address, const void *src, u32 size)
{
    CardCommandArg *cmd;

    CARDi_WaitPrevCommand();
    cardi_param.verified = TRUE;
    CARDi_WriteEnable();
    CARDi_CommandBegin(cardi_param.addr_width + 1 + size);
    CARDi_SendSpiAddressingCommand(address, 3);
    CARDi_CommArray(src, 0, size, CARDi_CommVerifyCore);
    CARDi_CommandEnd(0, 0);
    cmd = cardi_common.cmd;
    if (cmd->result == 0 && cardi_param.verified == 0)
        cmd->result = CARD_RESULT_FAILURE;
}

/* 0x0238750C: erase one flash sector. This older SDK row takes no length. */
void CARDi_EraseBackupSectorCore(u32 address)
{
    CARDi_WaitPrevCommand();
    CARDi_WriteEnable();
    CARDi_CommandBegin(cardi_param.addr_width + 1);
    CARDi_SendSpiAddressingCommand(address, 0xd8);
    CARDi_CommandEnd(cardi_backup_type->erase_sector, 0);
}
