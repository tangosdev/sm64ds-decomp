typedef unsigned char u8;
typedef unsigned int u32;

#define REG_CARD_SPI_CNT  (*(volatile unsigned short *)0x040001A0)
#define REG_CARD_SPI_DATA (*(volatile unsigned short *)0x040001A2)

typedef struct CardSpiParam {
    u32 unused;
    u32 count;
    const u8 *src;
    u8 *dst;
    u32 verified;
} CardSpiParam;

void fn_023879E8(CardSpiParam *param) {
    REG_CARD_SPI_DATA = 0;
    while (REG_CARD_SPI_CNT & 0x80) {
    }
    *param->dst = (u8)REG_CARD_SPI_DATA;
    param->dst++;
}
