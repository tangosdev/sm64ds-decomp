/* storage 0x0238DF5C (runtime 0x03805DF4): genuine OS_IRQTable[25], indexed by
 * IRQ bit in the hand-written OS_IrqHandler.  Mutable initialized data in the
 * original (plain OSIrqFunction array).  RELOCATION-BEARING. */
typedef void (*OSIrqFunction)(void);

extern void OSi_IrqVBlank(void);
extern void OSi_IrqTimer0(void);
extern void OSi_IrqTimer1(void);
extern void OSi_IrqTimer2(void);
extern void OSi_IrqTimer3(void);
extern void OSi_IrqDma0(void);
extern void OSi_IrqDma1(void);
extern void OSi_IrqDma2(void);
extern void OSi_IrqDma3(void);
extern void OS_IrqDummy(void);

OSIrqFunction OS_IRQTable[25] = {
    OSi_IrqVBlank,
    OS_IrqDummy,
    OS_IrqDummy,
    OSi_IrqTimer0,
    OSi_IrqTimer1,
    OSi_IrqTimer2,
    OSi_IrqTimer3,
    OS_IrqDummy,
    OSi_IrqDma0,
    OSi_IrqDma1,
    OSi_IrqDma2,
    OSi_IrqDma3,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy,
    OS_IrqDummy
};
