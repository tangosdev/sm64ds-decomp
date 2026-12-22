//cpp
#include "types.h"
#include "Ov007Work.h"
#include "Ov007Camera.h"
#include "Ov007Settings.h"
#include "Ov007Light.h"
#include "Ov007Texture.h"
#include "BMD_File.h"
#include "nitro/gx/g3x.h"
#include "nitro/fx/fx.h"
#include "Vector3Bits.h"
/* Kept (#821 r72): no C++ spelling of three named ints (VecFx32, Vector3, a
   plain or tagged struct, a temporary) copies memory to memory with ldm/stm;
   the same copy compiled as C does (measured on Picker_ResetPoints). */
/* Kept (#821 r75): byte-identical as C too, but its 11 Ov007Texture member
 * calls need C++. */

/* The lights' source points: lights[0] per menu, lights[1] in menu 0. */
extern "C" const VecFx32 data_ov007_020d7c28 = {
    0xf000,
    -0x10000,
    -0x5000,
};
extern "C" const VecFx32 data_ov007_020d7c34[3] = {
    {-0x1000, 0x1000, 0x1000},
    {-0x1000, 0x1000, 0x1000},
    {-0x1000, 0x1000, 0x1000},
};

extern "C" void Work_FadePalette(short n, int m);
extern "C" void *MenuFile_Get(int idx);
extern "C" void Texture_BindBmdData(void *tex, void *file, int i);
extern "C" void Work_SetCameraPreset(int self);
extern "C" void PrepareTextureVram(int r0);
extern "C" void FigureScene_Create(void);

extern "C" void MenuEffect_UploadTextures(void);
extern "C" void PickerScene_Create(int a, int b);
extern "C" void MeshScene_Create(void);
extern "C" void MenuFile_Release(int r0);

extern "C" void Work_LoadScene(int n) {
    int res = 0;
    int i;
    void *h;

    Work_FadePalette(0, 0);

    /* Kept (#821 r76): the Ov007Texture member calls keep this file C++ (r75: a C probe is
       identical), and C++ copies a VecFx32 memberwise (here and below). */
    *(Vector3Bits *)&gMenuWork->lights[0]->source = *(Vector3Bits *)&data_ov007_020d7c34[n];

    h = MenuFile_Get(0x16);
    for (i = 0; i < 11; i++) {
        Texture_BindBmdData(gMenuWork->textures[i], h, i);
    }

    {
        int t = gMenuWork->settings->language - 2;
        if (t >= 0) {
            void *h2;
            res = t + 0x20;
            h2 = MenuFile_Get(res);
            Texture_BindBmdData(gMenuWork->textures[2], h2, 0);
            Texture_BindBmdData(gMenuWork->textures[6], h2, 1);
        }
    }

    switch (n) {
    case 0: {
        Work_SetCameraPreset(1);
        G3X_SetShading(GX_SHADING_TOON);
        *(Vector3Bits *)&gMenuWork->lights[1]->source = *(Vector3Bits *)&data_ov007_020d7c28;
        gMenuWork->lights[1]->color = 0x18c6;
        PrepareTextureVram(0);
        FigureScene_Create();
        gMenuWork->modelGrowth = 0;
        gMenuWork->cameras[0]->ResetFadeModel();
        PrepareTextureVram(1);
        ((Ov007Texture *)gMenuWork->textures[8])->Load();
        ((Ov007Texture *)gMenuWork->textures[7])->Load();
        ((Ov007Texture *)gMenuWork->textures[6])->Load();
        ((Ov007Texture *)gMenuWork->textures[9])->Load();
        ((Ov007Texture *)gMenuWork->textures[10])->Load();
        MenuEffect_UploadTextures();
    } break;
    case 1:
        Work_SetCameraPreset(2);
        PrepareTextureVram(0);
        gMenuWork->cameras[0]->ResetFadeModel();
        PrepareTextureVram(1);
        ((Ov007Texture *)gMenuWork->textures[1])->Load();
        ((Ov007Texture *)gMenuWork->textures[3])->Load();
        ((Ov007Texture *)gMenuWork->textures[4])->Load();
        PickerScene_Create(gMenuWork->transitionMode, gMenuWork->figureIndex);
        break;
    case 2: {
        Work_SetCameraPreset(3);
        G3X_SetShading(GX_SHADING_HIGHLIGHT);
        Work_FadePalette(4, 0);
        PrepareTextureVram(0);
        gMenuWork->cameras[0]->ResetFadeModel();
        PrepareTextureVram(1);
        ((Ov007Texture *)gMenuWork->textures[2])->Load();
        ((Ov007Texture *)gMenuWork->textures[0])->Load();
        ((Ov007Texture *)gMenuWork->textures[10])->Load();
        MeshScene_Create();
    } break;
    }

    MenuFile_Release(0x16);
    if (res != 0) {
        MenuFile_Release(res);
    }
}
