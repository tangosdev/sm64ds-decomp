/* storage 0x0238DAF8 (runtime 0x03805990): backup device parameter table,
 * three device records plus zero terminator.  Consumers: CARD_spi.c /
 * CARDi_FindBackupType and card_driver.c. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef signed char s8;

typedef struct {
    u32 type;
    u32 total_size;
    u32 sector_size;
    u16 page_size;
    u16 addr_width;
    u32 times[6];   /* program_page, write_page, write_page_total, erase_page, erase_sector, erase_sector_total */
} CARDBackupType;

static const CARDBackupType cardi_backup_type_table[4] = {
    { 0x901, 0x200, 0x200, 0x10, 0x1, { 0x4F, 0x0, 0x0, 0x0, 0x0, 0x0 } },
    { 0xD01, 0x2000, 0x2000, 0x20, 0x2, { 0x4F, 0x0, 0x0, 0x0, 0x0, 0x0 } },
    { 0x1202, 0x40000, 0x10000, 0x100, 0x3, { 0x4F, 0x18A, 0x1270, 0x13498, 0x13498, 0x1270 } },
    { 0x0, 0x0, 0x0, 0x0, 0x0, { 0x0, 0x0, 0x0, 0x0, 0x0, 0x0 } }
};
