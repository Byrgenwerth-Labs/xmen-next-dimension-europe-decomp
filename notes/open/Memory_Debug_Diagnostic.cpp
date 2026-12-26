// Memory_Debug_Diagnostic of Memory_Manager.cpp, behind Memory_FreeBlock
//
// OPEN: 3 of 3 instructions differ. The original has `addiu sp,-16; jr ra; addiu sp,16` for its lines 2122 to 2145, and nothing else: all that it did
// was compiled away, only the space on the stack for a call with more than eight arguments stayed. The texts of that call are still there behind
// those of Memory_FreeBlock, and no instruction reads them:
//     "MEM_%s(%12.12s): curUsed=%8d; maxUsed=%8d(%5dK); Size=%8d(%5dK); Unused:%8d(%5dK)\n"
//     "USAGE"
// The records have a block without variables, so there was a local as well. What the condition was isn't known, so no code is written for it.

/*
================
Memory_Debug_Diagnostic

Does nothing
================
*/
void Memory_Debug_Diagnostic()
{
}
