/* The compiler of Windows for the shaders of D3D12. It has its own file, because windows.h and psyq.h use the same names. */
#include <stdio.h>

#include <windows.h>
#include <d3dcompiler.h>

#include "hlsl.h"

const void *Hlsl_Compile(const void *source, size_t size, int isVertex, size_t *codeSize)
{
    const D3D_SHADER_MACRO names[] = { { isVertex ? "VERTEX" : "FRAGMENT", "1" }, { NULL, NULL } };
    ID3DBlob *code = NULL, *errors = NULL;

    if (D3DCompile(source, size, "fine.hlsl", names, NULL, "main", isVertex ? "vs_5_1" : "ps_5_1",
                   D3DCOMPILE_OPTIMIZATION_LEVEL3, 0, &code, &errors) < 0) {
        fprintf(stderr, "%s\n", errors != NULL ? (const char *)errors->lpVtbl->GetBufferPointer(errors) : "The shader has an error.");
        return NULL;
    }
    *codeSize = code->lpVtbl->GetBufferSize(code);
    return code->lpVtbl->GetBufferPointer(code);
}
