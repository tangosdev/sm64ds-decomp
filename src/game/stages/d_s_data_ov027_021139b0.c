#include "types.h"

typedef struct {
    void *f000;
    void *f004;
    void *f008;
    void *f00c;
    void *f010;
} Lay0;

/* local extern: symbols.txt spelling, header decl not usable here */
extern Lay0 data_ov027_021139b0;
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN12daIDonketu_c16UpdateDeathStateEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7daOts_c13PlayStepSoundEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7daOts_c12PlayHitSoundEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7daOts_c17PlayShellHitSoundEv[];
/* local extern: symbols.txt spelling, header decl not usable here */
extern u8 _ZN7daOts_c14PlayDeathSoundEv[];

Lay0 data_ov027_021139b0 = {
    &_ZN12daIDonketu_c16UpdateDeathStateEv[0], &_ZN7daOts_c13PlayStepSoundEv[0],
    &_ZN7daOts_c12PlayHitSoundEv[0],           &_ZN7daOts_c17PlayShellHitSoundEv[0],
    &_ZN7daOts_c14PlayDeathSoundEv[0],
};
