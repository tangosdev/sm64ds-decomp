//cpp
/* unit020b7658 -- ov007 unit 0x020b7658..0x020b797c: 11 functions, .text only.
 *
 * The title menu's particle-effect module. ov007 is the title and
 * file-select menu program that dScDSMT_c hosts; outside dScDSMT_c it has
 * no ROM RTTI or vtable, so no class name is claimed and the file keeps the
 * unit<addr> name.
 *
 * What the code does. MenuEffect_Create (called from the menu's init
 * dispatcher, func_ov007_020b7138) takes a 0x3c00-byte block from the
 * "Effect" heap, makes a particle manager whose allocator is the bump
 * allocator MenuEffect_Alloc over that block, clears the two system
 * slots data_ov007_02103450[0..1] and hands the manager menu file 0x17
 * (func_ov007_020b3f20). MenuEffect_Destroy (called from
 * func_ov007_020b6f4c, which tears every menu module down) releases file
 * 0x17 and frees the block.
 * func_ov007_020b77ac seeds the four counters data_ov007_02103434..
 * 02103440 and installs func_ov007_020b7948 / MenuEffect_AllocPalVram as
 * manager callbacks; each callback returns one counter and moves it by its
 * argument. func_ov007_020b7708 spawns a system into an empty slot,
 * MenuEffect_RemoveSystem / MenuEffect_RemoveAllSystems remove one or both,
 * func_ov007_020b7690 returns a slot and MenuEffect_UpdateAndDraw runs the
 * manager.
 *
 * Edges: every function here touches this module's bss block
 * 0x02103434..0x02103458 or calls one that does, and nothing outside the
 * range touches it. The previous function, func_ov007_020b7594, is a
 * helper of func_ov007_020b6d40 and touches none of it; the next one,
 * MenuText_ClearMainPlane, belongs to the module whose bss block starts at
 * 0x02103458.
 *
 * Emission order: mwccarm 2004/b56 emits one .text section per function in
 * the reverse of source order, so the highest-address function is written
 * first here and the functions come out in ROM order.
 *
 */
#include "Particle__Manager.h"
#include "Particle__System.h"
#include "Ov007MenuMem.h"

extern "C" void SPLManager_Update(Particle::Manager *);
extern "C" void SPLManager_Draw(Particle::Manager *, Matrix4x3 *);
extern "C" void SPLManager_DeleteEmitter(Particle::Manager *, Particle::System *);
extern "C" int SPLManager_UploadTexturesEx(Particle::Manager *, u32 (*allocTexVram)(u32, u32));
extern "C" int SPLManager_UploadPalettesEx(Particle::Manager *, u32 (*allocPalVram)(u32, u32));
extern "C" char *SPLManager_New(char *(*alloc)(int), int, int, int, unsigned short);
extern "C" void SPLManager_LoadResources(Particle::Manager *, char *);
int GetVramTexEnd(void);
extern "C" int GetVramPalEnd(void);

extern int Texture_GetNextTexSlot(void);
extern int Texture_GetNextPlttSlot(void);
extern "C" void func_ov007_020b3edc(int);
extern "C" void *func_ov007_020b3f20(int);

extern char data_ov007_02102dd0[];
int data_ov007_02103434;
int data_ov007_02103438;
int data_ov007_0210343c;
int data_ov007_02103440;
int data_ov007_02103444;
char *data_ov007_02103448;
Particle::Manager *data_ov007_0210344c;
Particle::System *data_ov007_02103450[2];

u32 func_ov007_020b7948(u32 size, u32 isTexel4x4) {
    int r;
    if (isTexel4x4) {
        r = data_ov007_02103440;
        data_ov007_02103440 = r + size;
    } else {
        r = data_ov007_0210343c - size;
        data_ov007_0210343c = r;
    }
    return r;
}

u32 MenuEffect_AllocPalVram(u32 size, u32 fromLowAddress) {
    int r;
    if (fromLowAddress) {
        r = data_ov007_02103438;
        data_ov007_02103438 = r + size;
    } else {
        r = data_ov007_02103434 - size;
        data_ov007_02103434 = r;
    }
    return r;
}

char *MenuEffect_Alloc(int x) {
    char *rv = data_ov007_02103448 + data_ov007_02103444;
    data_ov007_02103444 += (x << 1) - (x & ~3);
    return rv;
}

void MenuEffect_Create(void) {
    int i;
    Particle::System *empty;
    data_ov007_02103448 = (char *)func_ov007_020c3df4(data_ov007_02102dd0, 0x3c00);
    data_ov007_02103444 = 0;
    data_ov007_0210344c = (Particle::Manager *)SPLManager_New(MenuEffect_Alloc, 2, 200, 0x23, 0x25);
    i = 0;
    empty = 0;
    do {
        data_ov007_02103450[i] = empty;
        i++;
    } while (i < 2);
    SPLManager_LoadResources(data_ov007_0210344c, static_cast<char *>(func_ov007_020b3f20(0x17)));
}

extern "C" void func_ov007_020b77ac(void) {
    data_ov007_02103440 = Texture_GetNextTexSlot();
    data_ov007_0210343c = GetVramTexEnd();
    data_ov007_02103438 = Texture_GetNextPlttSlot();
    data_ov007_02103434 = GetVramPalEnd();
    SPLManager_UploadTexturesEx(data_ov007_0210344c, func_ov007_020b7948);
    SPLManager_UploadPalettesEx(data_ov007_0210344c, MenuEffect_AllocPalVram);
}

void MenuEffect_Destroy(void) {
    func_ov007_020b3edc(0x17);
    if (data_ov007_02103448 == 0)
        return;
    func_ov007_020c3d1c(data_ov007_02103448);
    data_ov007_02103448 = 0;
}

void func_ov007_020b7708(int idx, void *pos) {
    if (data_ov007_02103450[idx] == 0) {
        Particle::System *system;
        data_ov007_02103450[idx] = data_ov007_0210344c->AddSystem(0, *static_cast<Vector3 *>(pos));
        system = data_ov007_02103450[idx];
        system->stopGenerate = 1;
    }
}

void MenuEffect_RemoveSystem(int c) {
    Particle::System *system = data_ov007_02103450[c];
    if (!system)
        return;
    SPLManager_DeleteEmitter(data_ov007_0210344c, system);
    data_ov007_02103450[c] = 0;
}

extern "C" void MenuEffect_RemoveAllSystems() {
    int i;
    for (i = 0; i < 2; i++) {
        MenuEffect_RemoveSystem(i);
    }
}

void *func_ov007_020b7690(int i) {
    return data_ov007_02103450[i];
}

void MenuEffect_UpdateAndDraw(Matrix4x3 *viewMatrix, int update) {
    if (update) {
        SPLManager_Update(data_ov007_0210344c);
    }
    SPLManager_Draw(data_ov007_0210344c, viewMatrix);
}

char data_ov007_02102dd0[] = {'E', 'f', 'f', 'e', 'c', 't', 0, 0};
