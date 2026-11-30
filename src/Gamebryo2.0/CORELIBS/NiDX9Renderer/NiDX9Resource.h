// File src: Gamebryo 2.3.0.1 (CoreLibs/NiDX9Renderer/NiDX9Resource.h).
#ifndef NIDX9RESOURCE_H
#define NIDX9RESOURCE_H

#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DDefines.h"
#include "Types.h"

// Base record of a pooled D3D resource (vertex/index buffer, texture).
// Type location src: Gamebryo 2.3.0.1.
class NiDX9Resource
{
public:
    // Type location src: Gamebryo 2.3.0.1.
    enum Type
    {
        TYPE_TEXTURE = 0,
        TYPE_TEXTURE_CUBE,
        TYPE_TEXTURE_VOLUME,
        TYPE_VERTEXBUFFER,
        TYPE_INDEXBUFFER,
        TYPE_INVALID = 0xFFFF,
        TYPE_COUNT
    };

    UInt32 m_uiResID;                 // 00. Name src: Gamebryo 1.2.2.6
    Type m_eType;                     // 04. Name src: Gamebryo 1.2.2.6
    UInt32 m_ePool;                   // 08 (D3DPOOL). Name src: Gamebryo 1.2.2.6
    UInt32 m_uiUsage;                 // 0C. Name src: Gamebryo 1.2.2.6
    LPDIRECT3DRESOURCE9 m_pkD3DResource; // 10. Name src: Gamebryo 1.2.2.6
};

#endif
