/* storage 0x0238DFF0 (runtime 0x03805E88): genuine PMi_BlinkPatternData[12],
 * LED blink bit patterns used by PMi_SwitchUtilityProc for patterns 4..15.
 * Mutable initialized data in the original. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed short s16;
typedef signed char s8;

typedef struct {
    u64 pattern;
    u16 patternSize;
    u16 patternResolution;
} PMiBlinkPatternData;

PMiBlinkPatternData PMi_BlinkPatternData[12] = {
    { 0xAA00000000000000, 8, 1 },
    { 0xCC00000000000000, 8, 1 },
    { 0xE380000000000000, 12, 1 },
    { 0xF0F0000000000000, 16, 1 },
    { 0xF83E000000000000, 20, 1 },
    { 0xFC00000000000000, 12, 1 },
    { 0xFF00000000000000, 16, 1 },
    { 0xFFC0000000000000, 20, 1 },
    { 0xFF00000000000000, 32, 1 },
    { 0xFF00FF0000000000, 32, 1 },
    { 0xFFFFFF0000000000, 32, 1 },
    { 0xC300000000000000, 40, 2 }
};
