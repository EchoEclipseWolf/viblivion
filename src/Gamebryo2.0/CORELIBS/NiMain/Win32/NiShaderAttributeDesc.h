// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderAttributeDesc.h).
#ifndef GAMEBRYO_NISHADERATTRIBUTEDESC_H
#define GAMEBRYO_NISHADERATTRIBUTEDESC_H

// Type location src: FNV PDB.
class NiShaderAttributeDesc
{
public:
    // Enum src: OR PDB.
    // Type location src: Gamebryo 1.2.2.6.
    enum ObjectType
    {
        OT_UNDEFINED = 0,
        OT_EFFECT_GENERALLIGHT = 1,
        OT_EFFECT_POINTLIGHT = 2,
        OT_EFFECT_DIRECTIONALLIGHT = 3,
        OT_EFFECT_SPOTLIGHT = 4,
        OT_EFFECT_ENVIRONMENTMAP = 5,
        OT_EFFECT_PROJECTEDSHADOWMAP = 6,
        OT_EFFECT_PROJECTEDLIGHTMAP = 7,
        OT_EFFECT_FOGMAP = 8,
        OT_COUNT = 9,
    };
    // Type location src: Gamebryo 1.2.2.6.
    enum Flags
    {
        ATTRIB_FLAGS_NONE       = 0x00000000,
        ATTRIB_FLAGS_RANGED     = 0x00000001,
        ATTRIB_FLAGS_HIDDEN     = 0x00000002
    };

    // Type location src: Gamebryo 1.2.2.6.
    enum AttributeType
    {
        ATTRIB_TYPE_UNDEFINED   = 0x00000000,
        ATTRIB_TYPE_BOOL        = 0x00000001,
        ATTRIB_TYPE_STRING      = 0x00000002,
        ATTRIB_TYPE_UNSIGNEDINT = 0x00000003,
        ATTRIB_TYPE_FLOAT       = 0x00000004,
        ATTRIB_TYPE_POINT2      = 0x00000005,
        ATTRIB_TYPE_POINT3      = 0x00000006,
        ATTRIB_TYPE_POINT4      = 0x00000007,
        ATTRIB_TYPE_MATRIX3     = 0x00000008,
        ATTRIB_TYPE_MATRIX4     = 0x00000009,
        ATTRIB_TYPE_COLOR       = 0x0000000A,
        ATTRIB_TYPE_TEXTURE     = 0x0000000B,
        ATTRIB_TYPE_FLOAT8      = 0x0000000C,
        ATTRIB_TYPE_FLOAT12     = 0x0000000D,
        ATTRIB_TYPE_COUNT
    };
};

#endif
