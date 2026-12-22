#include "types.h"

extern void LoadOverlay(int id);
extern void UnloadOverlay(int id);
extern int OVERLAY_2_ID;
extern int OVERLAY_3_ID;
extern int OVERLAY_4_ID;
extern int OVERLAY_5_ID;
extern int OVERLAY_6_ID;
extern int OVERLAY_7_ID;
extern int OVERLAY_75_ID;
extern unsigned char data_0209d4e0;
extern int data_0208ee4c;
extern int HasFileReadFailed(void);

int SceneOverlayCreateHook(int actorID);
void SceneOverlayDeleteHook(int actorID);
void UnloadSceneOverlay(int id);
void LoadSceneOverlay(int id);
int GetSceneOverlayID(int id);
int IsMinigameActorID(unsigned int id);

int IsMinigameActorID(unsigned int id) {
    if (id >= 0x169 && id <= 0x186)
        return 1;
    return 0;
}

int GetSceneOverlayID(int id) {
    if (IsMinigameActorID(id))
        return (int)&OVERLAY_6_ID;

    switch (id) {
    case 3:
    case 6:
    case 7:
        return (int)&OVERLAY_2_ID;
    case 5:
        return (int)&OVERLAY_5_ID;
    case 1:
        return (int)&OVERLAY_7_ID;
    case 2:
    case 4:
    case 8:
        return (int)&OVERLAY_3_ID;
    case 0x168:
        break;
    }
    return -1;
}

/* Load overlay id, if any (-1 is none); overlay 6 loads overlay 4 first. */
void LoadSceneOverlay(int id) {
    if (id == -1)
        return;
    if (id == (int)&OVERLAY_6_ID)
        LoadOverlay((int)&OVERLAY_4_ID);
    LoadOverlay(id);
}

/* Unload overlay id, if any (-1 is none); overlay 6 takes overlay 4 out
   with it. */
void UnloadSceneOverlay(int id) {
    if (id == -1)
        return;
    UnloadOverlay(id);
    if (id != (int)&OVERLAY_6_ID)
        return;
    UnloadOverlay((int)&OVERLAY_4_ID);
}

/* The create hook InstallSceneOverlayHooks installs: before process id is created
   (CallCreateHook), load its scene overlay (GetSceneOverlayID), unless it
   is the one the delete hook kept loaded, which is taken over instead.
   The overlay kept before it is unloaded. Id 6 also loads overlay 75
   once. A failed load (HasFileReadFailed) returns 3, which stops the create;
   else 2. */
int SceneOverlayCreateHook(int id) {
    int ov;
    int old;

    if ((id == 6) && (data_0209d4e0 == 0)) {
        LoadSceneOverlay((int)&OVERLAY_75_ID);
        if (HasFileReadFailed()) {
            return 3;
        }
        data_0209d4e0 = 1;
    }
    ov = GetSceneOverlayID(id);
    if (ov != (-1)) {
        old = data_0208ee4c;
        if (ov == old) {
            data_0208ee4c = -1;
        } else {
            if (old != (-1)) {
                UnloadSceneOverlay(old);
                data_0208ee4c = -1;
            }
            LoadSceneOverlay(ov);
            if (HasFileReadFailed()) {
                return 3;
            }
        }
    }
    return 2;
}

/* The delete hook InstallSceneOverlayHooks installs (CallDeleteHook, after a process
   is cleaned up): keep the process's scene overlay loaded in data_0208ee4c
   for the next create hook, unloading the one kept before. Deleting id 1
   also unloads overlay 75. */
void SceneOverlayDeleteHook(int id) {
    if (id == 1 && data_0209d4e0 != 0) {
        UnloadSceneOverlay((int)&OVERLAY_75_ID);
        data_0209d4e0 = 0;
    }
    id = GetSceneOverlayID(id);
    if (id == -1) {
        return;
    }
    if (data_0208ee4c != -1) {
        UnloadSceneOverlay(data_0208ee4c);
    }
    data_0208ee4c = id;
}

/* Load one scene ID's overlay ahead of its process: the create hook loads it,
   then the delete hook keeps it loaded for the next create hook. */
void PreloadSceneOverlay(int actorID) {
    SceneOverlayCreateHook(actorID);
    SceneOverlayDeleteHook(actorID);
}

void InstallSceneOverlayHooks(void) {
    extern int (*gCreateHook)(int actorID);
    extern void (*gDeleteHook)(int actorID);
    gCreateHook = SceneOverlayCreateHook;
    gDeleteHook = SceneOverlayDeleteHook;
}
