// tgtDetect_Alpha of PS2/Renderer/Character/ps2render.cpp, behind tgtDraw_All_Beams
//
// OPEN: 15 of 25 instructions differ. The original fills the slots behind both jumps to `lui v0,%hi(g_pTextureManager)` with that lui (`beql v0,zero` and
// `beqz v0`, `lui v0` behind each), and pTex is in v1 and the result in v0 before pTex is tested (`beqz v1`, `move v0,zero`).
// Tried: about 100 forms, among them `return pTex && (pTex->nFlags & 1) ? 2 : 0`, `* 2`, `<< 1`, one variable for the result, the ifs nested, turned round
// and joined, else, switch, code behind the return, the call inside `do { } while (0)`, and several arms that all do the same. The best has 13 of 25: `pTex ?
// (pTex->nFlags & 1) * 2 : 0`.
// The slots look as if the label of the call was made late, when two equal ends of the function were joined. The original may have had its lines 12268 to
// 12270 twice: nType is never read, and the closing brace stands 20 lines further down, on line 12290.

/*
================
tgtDetect_Alpha

Tells how transparent an object is: 4 it is so itself, 2 its texture may be, 0 not at all
================
*/
int tgtDetect_Alpha(tgt_Object_Type *object_p, MODEL_STRUCT *model_p, char *instance_p, int nType)
{
    texturecontainer_t *pTex;

    if (object_p->alpha_type)
    {
        return 4;
    }
    if (object_p->alpha && object_p->alpha < 128)
    {
        return 4;
    }

    pTex = g_pTextureManager->GetTextureInfo(object_p->nTex);
    if (!pTex)
    {
        return 0;
    }
    return (pTex->nFlags & 1) ? 2 : 0;
}
