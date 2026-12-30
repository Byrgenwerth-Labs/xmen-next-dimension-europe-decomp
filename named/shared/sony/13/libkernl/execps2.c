/*
 * File name is ours: src/libkernl/execps2.c
 * PlayStation 2 libkernl EE program and OSD execution wrappers.
 */

#include "ee.h"

/* Without a name in this program (gcc2_compiled. at 0x22f788); this one isn't the program's. */
extern void TerminateLibrary(void);

/* Shut down library state and transfer execution to a loaded EE program via _ExecPS2. */
int ExecPS2(void *entry, void *gp, int argc, char **argv)
{
    TerminateLibrary();
    return _ExecPS2(entry, gp, argc, argv);
}

/* Shut down library state and load and execute an EE ELF via _LoadExecPS2. */
void LoadExecPS2(const char *filename, int argc, char **argv)
{
    TerminateLibrary();
    _LoadExecPS2(filename, argc, argv);
}

/* Shut down library state and return control to the PS2 OSD via _ExecOSD. */
void ExecOSD(int argc, char **argv)
{
    TerminateLibrary();
    _ExecOSD(argc, argv);
}
