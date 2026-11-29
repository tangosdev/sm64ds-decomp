#include "types.h"

typedef struct {
    u32 w[1];
} Lay0;
typedef struct {
    void *f000;
} Lay1;
typedef struct {
    u32 w[1];
} Lay2;
typedef struct {
    u32 w[1];
} Lay3;
typedef struct {
    u32 w[1];
} Lay4;
typedef struct {
    void *f000;
} Lay5;
typedef struct {
    u32 w[4];
} Lay6;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 fsi_digest_key_len;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay1 fsi_digest_key_ptr;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay2 data_0209a048;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay3 data_0209a044;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay4 data_0209a040;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay5 data_0209a03c;
/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay6 data_0209a054;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 fsi_def_digest_key[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 func_02057e30[];

Lay0 fsi_digest_key_len = {{
    0x00000040,
}};
Lay1 fsi_digest_key_ptr = {
    &fsi_def_digest_key[0],
};
Lay2 data_0209a048 = {{
    0x006d6f72,
}};
Lay3 data_0209a044 = {{
    0x00002f3a,
}};
Lay4 data_0209a040 = {{
    0xffffffff,
}};
Lay5 data_0209a03c = {
    &func_02057e30[0],
};
Lay6 data_0209a054 = {{
    0x5a827999,
    0x6ed9eba1,
    0x8f1bbcdc,
    0xca62c1d6,
}};
