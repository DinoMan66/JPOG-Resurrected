// TPile - kernel-internal declaration: a bump allocator that grows in fixed-size blocks.
// Each block starts with a link to the next block; the usable memory follows it.
#ifndef TKERNELPILE_H
#define TKERNELPILE_H

__declspec(dllexport) void* __stdcall tmemalign(int alignment, int size);
__declspec(dllexport) void* __stdcall trealloc(void* p, int size);

#include "TPile.h"
#endif
