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

void fn_02387998(CardSpiParam *param) {
    volatile unsigned short discard;
    REG_CARD_SPI_DATA = *param->src;
    param->src++;
    while (REG_CARD_SPI_CNT & 0x80) {
    }
    discard = REG_CARD_SPI_DATA;
}
