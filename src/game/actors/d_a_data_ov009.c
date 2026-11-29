#include "types.h"

extern void _ZN8dActor_c12BeforeRenderEv();
extern void _ZN8dActor_c11AfterRenderEj();
extern void _ZN9daSBird_c16OnPendingDestroyEv();
extern void _ZN7fBase_c9Virtual34Ejj();
extern void _ZN7fBase_c9Virtual38Ejj();
extern void _ZN7fBase_c13OnHeapCreatedEv();
extern void (*data_ov009_02113980[6])(void);
extern void _ZN9daSBird_cD1Ev();
extern void _ZN9daSBird_cD0Ev();
extern void _ZN8dActor_c13OnYoshiTryEatEv();
extern void _ZN8dActor_c13OnTurnIntoEggER7daPly_c();
extern void _ZN8dActor_c9Virtual50Ev();
extern void _ZN8dActor_c15OnGroundPoundedERS_();
extern void (*data_ov009_02113998[6])(void);
extern void _ZN8dActor_c11OnAttacked1ERS_();
extern void _ZN8dActor_c11OnAttacked2ERS_();
extern void _ZN8dActor_c8OnKickedERS_();
extern void _ZN8dActor_c8OnPushedERS_();
extern void _ZN8dActor_c24OnHitByCannonBlastedCharERS_();
extern void _ZN8dActor_c15OnHitByMegaCharER7daPly_c();
extern void _ZN8dActor_c19OnHitFromUnderneathERS_();
extern void _ZN8dActor_c16OnAimedAtWithEggEv();
extern void _ZN8dActor_c25OnAimedAtWithEggReturnVecEv();
extern void (*data_ov009_021139b0[9])(void);

void (*data_ov009_02113998[6])(void) = {_ZN9daSBird_cD1Ev,
                                        _ZN9daSBird_cD0Ev,
                                        _ZN8dActor_c13OnYoshiTryEatEv,
                                        _ZN8dActor_c13OnTurnIntoEggER7daPly_c,
                                        _ZN8dActor_c9Virtual50Ev,
                                        _ZN8dActor_c15OnGroundPoundedERS_};

void (*data_ov009_02113980[6])(void) = {
    _ZN8dActor_c12BeforeRenderEv, _ZN8dActor_c11AfterRenderEj, _ZN9daSBird_c16OnPendingDestroyEv,
    _ZN7fBase_c9Virtual34Ejj,     _ZN7fBase_c9Virtual38Ejj,    _ZN7fBase_c13OnHeapCreatedEv};

void (*data_ov009_021139b0[9])(void) = {_ZN8dActor_c11OnAttacked1ERS_,
                                        _ZN8dActor_c11OnAttacked2ERS_,
                                        _ZN8dActor_c8OnKickedERS_,
                                        _ZN8dActor_c8OnPushedERS_,
                                        _ZN8dActor_c24OnHitByCannonBlastedCharERS_,
                                        _ZN8dActor_c15OnHitByMegaCharER7daPly_c,
                                        _ZN8dActor_c19OnHitFromUnderneathERS_,
                                        _ZN8dActor_c16OnAimedAtWithEggEv,
                                        _ZN8dActor_c25OnAimedAtWithEggReturnVecEv};
