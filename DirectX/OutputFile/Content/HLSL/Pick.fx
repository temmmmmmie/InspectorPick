#ifndef _PICK
#define _PICK

#include "value.fx"

Texture2D g_DataTarget : register(t0);
RWStructuredBuffer<uint> ID : register(u0);
#define POS g_vec2_0


[numthreads(1, 1, 1)]
void CS_GetId(int3 _ID : SV_DispatchThreadID)
{
    ID[0] = g_DataTarget[POS];
    
}
#endif