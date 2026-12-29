/* Our minimal EE header for the miniLZO release build with fm.py. */
#include <stddef.h>

extern "C" {
int memcmp(const void *, const void *, size_t);
void *memcpy(void *, const void *, size_t);
void *memmove(void *, const void *, size_t);
void *memset(void *, int, size_t);
}
