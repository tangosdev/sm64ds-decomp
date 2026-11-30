# ARM7 semantic-name evidence

Every non-`fn_0238xxxx` name in `src/` is cross-version lineage evidence, never
invention. The SM64DS ROM is stripped; names are adopted only after the bytes
independently prove the same code lineage. Three evidence sources:

## 1. Genuine Nitro SDK wireless driver source (leak-derived)

`ntrtwl/NitroSDK` public repo, `libraries/wl_arm7/src/` — same library family as
SM64DS's wireless driver at a later SDK revision. Membership and names were
confirmed byte-exact against it:

| Module file | Names adopted |
|---|---|
| `TxCtrl.c` | `TxqEndPsPoll` (hidden function enrolled from it), TxCtrl monolith membership (37 rows) |
| `RxCtrl.c` | `InitRxCtrl`, `DefragTimerTask`, `MoreDefragment`, `NewDefragment`, `DefragTask`, `CheckChallengeText`, `SetChallengeText`, `RxBeaconFrame`, `RxManCtrlTask`, `RxMpAckFrame` + monolithic membership proof (25/25 rows 1:1) |
| `WlIntr.c` | `InitializeIntr`, `CheckKeyTxEnd`, `MultiPollRevicedClearSeq` (genuine typo), `AdjustRingPointer`, `MacBugTxMp` (hidden), `SetParentTbttTxq`, `WlIntrStartRx`, `WlIntrStartTx`, `WlIntrMpEnd`, `WlIntrRxEnd`, `WlIntrTxEnd`, `WlIntrRxCntup`, `WlIntrTxErr`, `WlIntrRfWakeup`, `WlIntrActEnd`, `WlIntrTbtt`, `WlIntrPreTbtt`, `WlIntr` — now one byte-exact 20-row TU |
| `WlIntrTask.c` | the six interrupt task routines in `wl_intr_task.c` |
| `Marionea` (`NathaanTFM/arm7decomp`) | earlier independent reconstruction of the same driver; `wlMan` fixed-address macro, `RateBit2Element`, RXFRM/BEACON_FRAME type shapes |

Documented vintage drift (SM64DS is SDK-1 era): split count-overflow handlers,
older direct `CheckKeyTxEnd`, two-priority `SetParentTbttTxq`, SNDPlayer
playerId at +2 not +1. See `proto_work/WLINTR_MONOLITH_REPORT.md`,
`proto_work/RXCTRL_MONOLITH_REPORT.md`.

## 2. `999-code-reference/symbols7.x` (full original ARM7 symbol map of another DS game)

Authoritative Nintendo symbol spellings: `SND_SetTrackAllocatableChannel`,
`SND_InvalidateSeq`, `SNDi_SetTrackParam`, `WMSP_*` request names.

## 3. pret decomps (pokeheartgold/pokediamond ARM7, leak-based file structure)

SDK/OS module names: `OS_IrqHandler_ThreadSwitch`, `OS_UnlockCartridge` /
`OS_UnLockCartridge` alias pair, `OSi_WaitByLoop` (out-of-line in this vintage),
`OS_InitLock`; `snd_seq` family `GetPlayerTrack`, `PlayerSeqTick`,
`ReleaseTrackChannelAll`, `InitPlayer`, `StartTrack`, `InitTrack`, `ReadArg`,
`ReadVarLen`, `Read24`, `Read16`, `ReadByte`, `CacheReadByte`, `InitCache`,
`SNDi_SetPlayerParam`, `SND_InvalidateBank`; RTC/MIC/PXI/CTRDG module naming.

## Adoption rule

A name is written into production only after the corresponding bytes match
zero-diff at exact placement. Where versions diverge, the difference is
documented in the file or the proto_work report rather than silently copying
the reference spelling.
