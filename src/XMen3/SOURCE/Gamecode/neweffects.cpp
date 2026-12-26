// neweffects.cpp -- effects that act on one object for a time: they change its colour and size, and own the beam and the particles that go with it

#include "types.h"
#include "functions.h"
#include "globals.h"
#include "library.h"
#include "../../../Paradox/PxDebug.h"

void (*fx_process_control[35])(GS_Object_Type *) = { NULL };
EFFECT_ARRAY_t g_EffectArray;
int g_nNumEffects;

/*
================
NewEffect_Destructor

The array calls it for each effect that goes. When the effect was on a fighter, the fighter's reference to it goes too
================
*/
void NewEffect_Destructor(void *pData)
{
    EFFECT_OBJECT_DEF_t *pEffect = (EFFECT_OBJECT_DEF_t *) pData;    // our name

    if (pEffect->effect.pObject && pEffect->effect.pObject->object_number < 3)
    {
        EFFECT_PTR_DEF_t *pPtr;

        pPtr = EffectSystem_FindGObjectRef((G_Object_Type *) pEffect->effect.pObject, pEffect);
        if (pPtr)
        {
            pPtr->header.free = 1;
        }
    }
}

/*
================
EffectSystem_NullParent

Makes the owner of the effect forget it
================
*/
void EffectSystem_NullParent(effectdesc_t *pEffect)
{
    GS_Object_Type *pObject;

    pObject = pEffect->pOwnerObject;
    if (pObject)
    {
        if (pObject->pHitEffect == pEffect)
        {
            pObject->pHitEffect = NULL;
        }
    }
}

/*
================
EffectSystem_Initialize
================
*/
void EffectSystem_Initialize()
{
    g_nNumEffects = 0;

    if (!g_EffectArray.header.mem_ptr)
    {
        Array_Initialise(&g_EffectArray, 64, sizeof(EFFECT_OBJECT_DEF_t), 2, NewEffect_Destructor);
    }
}

/*
================
EffectSystem_UnInitialize
================
*/
void EffectSystem_UnInitialize()
{
    g_nNumEffects = 0;

    if (g_EffectArray.header.mem_ptr)
    {
        Array_UnInitialise(&g_EffectArray);
    }
}

/*
================
EffectSystem_ApplyEffect

Gives the effect's object the colour and the size that it has at this point of the effect, 0 at its start and 1 at its end
================
*/
void EffectSystem_ApplyEffect(float fLerp, effectdesc_t *pEffect)
{
    float fBacklerp = 1.0f - fLerp;

    if (pEffect->pObject)
    {
        if (pEffect->nFlags & 1)
        {
            // the order is red, blue, green, alpha. Nothing in the release makes an effect, so nothing shows whether that was meant
            pEffect->pObject->red = (short) (pEffect->pnColor1[0] * fBacklerp + pEffect->pnColor2[0] * fLerp);
            pEffect->pObject->blue = (short) (pEffect->pnColor1[1] * fBacklerp + pEffect->pnColor2[1] * fLerp);
            pEffect->pObject->green = (short) (pEffect->pnColor1[2] * fBacklerp + pEffect->pnColor2[2] * fLerp);
            pEffect->pObject->alpha = (short) (pEffect->pnColor1[3] * fBacklerp + pEffect->pnColor2[3] * fLerp);
        }

        if (pEffect->nFlags & 8)
        {
            pEffect->pObject->xs = pEffect->pfScale1[0] * fBacklerp + pEffect->pfScale2[0] * fLerp;
            pEffect->pObject->ys = pEffect->pfScale1[1] * fBacklerp + pEffect->pfScale2[1] * fLerp;
            pEffect->pObject->zs = pEffect->pfScale1[2] * fBacklerp + pEffect->pfScale2[2] * fLerp;
        }
    }
}

/*
================
EffectSystem_RemoveEffect

Frees the effect's place in the array
================
*/
void EffectSystem_RemoveEffect(effectdesc_t *pEffect)
{
    EFFECT_OBJECT_DEF_t *pFX;

    pFX = (EFFECT_OBJECT_DEF_t *) g_EffectArray.header.used;
    while (pFX)
    {
        if (&pFX->effect == pEffect)
        {
            pFX->header.free = 1;
            EffectSystem_NullParent(&pFX->effect);
        }
        pFX = (EFFECT_OBJECT_DEF_t *) pFX->header.next;
    }
}

/*
================
EffectSystem_DestroyEffect

Ends an effect with everything that belongs to it: its object (unless flag 0x80 says to leave it), its particles and its beam. The
description that it returns is empty afterwards
================
*/
effectdesc_t *EffectSystem_DestroyEffect(effectdesc_t *pDesc)
{
    CParticleGenerator *pGen;
    GS_Object_Type *pOwner;

    pOwner = pDesc->pOwnerObject;

    if (pDesc->pObject)
    {
        if (!(pDesc->nFlags & 0x80))
        {
            pDesc->pObject->header.free = 1;
            pDesc->pObject->hidden_f = 1;
        }
    }

    pGen = Particle_Find_Generator(pDesc);
    while (pGen)
    {
        Particle_Destroy_Generator(pGen);
        pGen = Particle_Find_Generator(pDesc);
    }

    if (pDesc->pBeam)
    {
        BeamSystem_KillBeam(pDesc->pBeam);
        pDesc->pBeam = NULL;
    }

    if (pDesc->pGen)
    {
        Particle_Destroy_Generator(pDesc->pGen);
        pDesc->pGen = NULL;
    }

    if (pDesc->pGen2)
    {
        Particle_Destroy_Generator(pDesc->pGen2);
        pDesc->pGen2 = NULL;
    }

    if (pDesc == pOwner->pHitEffect)
    {
        pOwner->pHitEffect = NULL;
    }
    if (pDesc == pOwner->pEffect)
    {
        pOwner->pEffect = NULL;
    }

    EffectSystem_RemoveEffect(pDesc);
    memset(pDesc, 0, sizeof(effectdesc_t));

    return pDesc;
}

/*
================
EffectSystem_Update

Moves every effect on: counts them, ends those whose time is over, and calls the function of the others
================
*/
void EffectSystem_Update()
{
    float fLerp;
    EFFECT_OBJECT_DEF_t *pFX;

    g_nNumEffects = 0;

    pFX = (EFFECT_OBJECT_DEF_t *) g_EffectArray.header.used;
    while (pFX)
    {
        fLerp = (loop - pFX->effect.fTimestamp) / pFX->effect.fLifetime;

        if (fLerp >= 1.0f)
        {
            EffectSystem_DestroyEffect(&pFX->effect);
        }
        else
        {
            g_nNumEffects++;

            EffectSystem_ApplyEffect(fLerp, &pFX->effect);

            if (pFX->effect.EffectCallback)
            {
                pFX->effect.EffectCallback(&pFX->effect);
            }
        }

        pFX = (EFFECT_OBJECT_DEF_t *) pFX->header.next;
    }
}

/*
================
EffectSystem_ProcessDefault

Calls the function of the character whose animation the object plays, unless it is between two animations. The release has no
such functions: fx_process_control is empty
================
*/
void EffectSystem_ProcessDefault(GS_Object_Type *pObject)
{
    int owner;

    if (!pObject->animation_info.tween_f || !pObject->animation_info.tween_current)
    {
        owner = anim_p_info[pObject->animation_info.current_animation]->owner;

        if (fx_process_control[owner])
        {
            fx_process_control[owner](pObject);
        }
    }
}

/*
================
EffectSystem_CheckEffects
================
*/
void EffectSystem_CheckEffects()
{
    for (int i = 1; i < 3; i++)    // i: our name
    {
        EffectSystem_ProcessDefault((GS_Object_Type *) &G_Objects[i]);
    }
}

/*
================
EffectSystem_Trigger_Event
================
*/
void EffectSystem_Trigger_Event(G_Object_Type *object_p, unsigned int nTrigger, unsigned int nArg)
{
}

/*
================
EffectSystem_FindGObjectRef

Finds the reference to an effect in the fighter's own list. NULL when it isn't there
================
*/
EFFECT_PTR_DEF_t *EffectSystem_FindGObjectRef(G_Object_Type *pObject, EFFECT_OBJECT_DEF_t *pEffect)
{
    EFFECT_PTR_DEF_t *pFX;

    if (!pEffect)
    {
        return NULL;
    }

    for (pFX = (EFFECT_PTR_DEF_t *) pObject->pEffectsArray->header.used; pFX; pFX = (EFFECT_PTR_DEF_t *) pFX->header.next)
    {
        if (pFX->pEffect == pEffect)
        {
            return pFX;
        }
    }
    return NULL;
}
