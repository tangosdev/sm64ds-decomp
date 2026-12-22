//cpp
#include "Ov007Work.h"
#include "Ov007Model.h"
#include "Ov007Figure.h"

extern "C" void Model_FadeToBoneAnim(Ov007Model *m, int i, int startFrame, int fadeFrames);
extern "C" void Model_StartBoneAnim(Ov007Model *m, int i, int startFrame);
extern "C" void Model_StartTexSeqAnim(Ov007Model *m, int i, int startFrame);
extern "C" void Model_StartTexSrtAnim(Ov007Model *m, int i, int startFrame);

/* Starts animation `anim` of the menu model at startFrame: the bone
 * animation, cross-faded over fadeFrames when that is positive and
 * otherwise started outright with the model shown, then the
 * texture-pattern and texture-SRT animations. Animation 0 also starts
 * animation 0 on both figures; any other holds theirs
 * (Ov007Figure::HoldAnim). */
extern "C" void FigureScene_StartAnim(int anim, int startFrame, int fadeFrames) {
    if (fadeFrames > 0) {
        Model_FadeToBoneAnim(gMenuWork->model, anim, startFrame, fadeFrames);
    } else {
        Model_StartBoneAnim(gMenuWork->model, anim, startFrame);
        gMenuWork->model->visible = 1;
        gMenuWork->model->animTick = 1;
    }
    Model_StartTexSeqAnim(gMenuWork->model, anim, startFrame);
    Model_StartTexSrtAnim(gMenuWork->model, anim, startFrame);
    if (anim == 0) {
        gMenuWork->figure->func_ov007_020be980(0, startFrame);
        gMenuWork->altFigure->func_ov007_020be980(0, startFrame);
    } else {
        gMenuWork->figure->HoldAnim();
        gMenuWork->altFigure->HoldAnim();
    }
}
