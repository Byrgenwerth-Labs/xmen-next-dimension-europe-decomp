// fe_mcutil.cpp -- the memory card in the front end
// Example for tools/rules.c: a second break in an unoptimised file, where the original's code shows it. The function matches, and accepted.csv has the place; it lacks the comment here

#include "types.h"
#include "functions.h"
#include "globals.h"

/*
================
mcDrawMsg
================
*/
void mcDrawMsg()
{
    int iMsgType = g_sMcMsgInfo.iMsgType;
    char *p_str = g_sMcMsgInfo.p_strMsg;

    if (g_sMcMsgInfo.iDrawMsg_f)
    {
        switch (iMsgType)
        {
        case 0:
        case 1:
            break;
        case 4:
            DispDialog(p_str);
            break;
        case 2:
            display_err(p_str);
            break;

            break;    //! R17 match
        case 3:
            drawSaveConfirmMsg();
            break;
        default:
            break;
        }
    }
}
