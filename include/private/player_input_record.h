#ifndef PRIVATE_PLAYER_INPUT_RECORD_H
#define PRIVATE_PLAYER_INPUT_RECORD_H

#include "nitro/spi/tp.h"

/* One frame's input as the link exchanges it, 0x24 bytes. UpdateLinkInput
 * samples this console's into data_020a1040 every frame; data_020a1154 holds
 * the four players' (InitLink clears all 0x90 bytes). The layout is
 * UpdateLinkInput's. Every user is in src/engine/link/unit0203d7b8.cpp. */
typedef struct PlayerInputRecord {
    s32 frame;    /* 0x00 -- counted up once per frame by UpdateLinkInput */
    TPData touch; /* 0x04 -- the calibrated sample ReadTouchPanel returns */
    /* 0x0c -- 0x8000 set every frame (UpdateLinkInput), 0x4000 the load request
     * (RaiseLoadRequest, ClearLoadRequest), 0x1000 the link handshake
     * (func_0203d868, func_0203d81c), bit 0 a handshake wait (InitLink) */
    u16 flags;
    u16 keys;          /* 0x0e -- pressed buttons */
    u16 inputYaw;      /* 0x10 -- the camera's input yaw (SetLocalInputYaw) */
    /* 0x12 -- the link settings bytes (LinkSettings.h: GetLinkByte,
     * SetLinkByte); the last is the desync check (LINK_BYTE_SYNC_*) */
    u8 settings[0x11];
    u8 unk23; /* 0x23 -- never read or written */
} PlayerInputRecord;

typedef char PlayerInputRecord_size_must_be_0x24[sizeof(PlayerInputRecord) == 0x24 ? 1 : -1];

extern PlayerInputRecord data_020a1040;    /* this console's */
extern PlayerInputRecord data_020a1154[4]; /* the four players' */

#endif
