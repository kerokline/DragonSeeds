#ifndef HLSL_H
#define HLSL_H
#include <stddef.h>

/* The code of D3D12 (DXBC) for fine.hlsl, or null with a message. The memory stays until the program ends. */
const void *Hlsl_Compile(const void *source, size_t size, int isVertex, size_t *codeSize);

#endif
