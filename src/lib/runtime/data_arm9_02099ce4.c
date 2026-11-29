#include "types.h"

typedef struct {
    void *f000;
    void *f004;
} Lay0;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay1;
typedef struct {
    void *f000;
    void *f004;
    void *f008;
} Lay2;
typedef struct {
    u32 w[4];
} Lay3;
typedef struct {
    u32 w[5];
} Lay4;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 _ZTIN5mHeap6Heap_tE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 _ZTIN5mHeap11SolidHeap_tE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 _ZTIN5mHeap9ExpHeap_tE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 _ZTSN5mHeap6Heap_tE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 _ZTSN5mHeap9ExpHeap_tE;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi17__class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTVN3abi20__si_class_type_infoE[1];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZTSN5mHeap11SolidHeap_tE[];

Lay0 _ZTIN5mHeap6Heap_tE = {
    &_ZTVN3abi17__class_type_infoE[0],
    &_ZTSN5mHeap6Heap_tE,
};
Lay1 _ZTIN5mHeap11SolidHeap_tE = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTSN5mHeap11SolidHeap_tE[0],
    &_ZTIN5mHeap6Heap_tE,
};
Lay2 _ZTIN5mHeap9ExpHeap_tE = {
    &_ZTVN3abi20__si_class_type_infoE[0],
    &_ZTSN5mHeap9ExpHeap_tE,
    &_ZTIN5mHeap6Heap_tE,
};
Lay3 _ZTSN5mHeap6Heap_tE = {{
    0x486d354e,
    0x36706165,
    0x70616548,
    0x0045745f,
}};
Lay4 _ZTSN5mHeap9ExpHeap_tE = {{
    0x486d354e,
    0x39706165,
    0x48707845,
    0x5f706165,
    0x00004574,
}};
