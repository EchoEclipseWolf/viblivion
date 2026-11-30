// File src: OR PDB (W:/Altar/Oblivion/Sources/BSShared/BSTestObjects.cpp).
#include "BSShared/BSTestObjects.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiLines.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriShape.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTriStrips.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiVertexColorProperty.h"
#include "Gamebryo2.0/CORELIBS/NiParticle/NiPSysEmitter.h"
#include <math.h>
#include <stdlib.h>
#include "Types.h"
#include <vector>

// GLOBAL PC1.2.1 0x00B25550 XB1.2.1 ? PC1.2 0x00B26718 PC1.1 0x00AE69E8 PC1.0 0x00AD13D8 XB1.0 ?. Name src: inferred
extern const NiColorA g_akCoordinateJackColors[3] = { NiColorA(1.0f, 0.0f, 0.0f, 1.0f), NiColorA(0.0f, 1.0f, 0.0f, 1.0f), NiColorA(0.0f, 0.0f, 1.0f, 1.0f) };

// Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
// FUNCTION PC1.2.1 0x006FBBA0 XB1.2.1 0x825A8248 PC1.2 0x007B4820 PC1.1 0x0076C5E0 PC1.0 0x0076C8E0 XB1.0 ?.

// Builds a display box mesh from its full extents, with an optional uniform vertex colour. 
// GLOBAL PC1.2.1 0x00B3F4C8 XB1.2.1 ? PC1.2 0x00B9E748 PC1.1 0x00B639E0 PC1.0 0x00B49D68 XB1.0 ? `BSTestObjects::CreateBox'::`3'::s_akCorners. Name src: inferred
// GLOBAL PC1.2.1 0x00B3F528 XB1.2.1 ? PC1.2 0x00B9E7A8 PC1.1 0x00B63A40 PC1.0 0x00B49DC8 XB1.0 ? `BSTestObjects::CreateBox'::`3'::$S1. Name src: inferred
// GLOBAL PC1.2.1 0x00A7D338 XB1.2.1 ? PC1.2 0x00A87CB0 PC1.1 0x00A52628 PC1.0 0x00A41AE8 XB1.0 ? `BSTestObjects::CreateBox'::`3'::s_kTriangles. Name src: inferred
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006FBC40 XB1.2.1 0x825A82D8 PC1.2 0x007B48C0 PC1.1 0x0076C660 PC1.0 0x0076C960 XB1.0 ?.
NiAVObject* BSTestObjects::CreateBox(NiPoint3& arExtents, const NiColorA* color)
{
    // Corner directions of a unit box; the NiPoint3 constructor makes it a guarded first-use initialisation.
    static NiPoint3 s_akCorners[8] = {
        NiPoint3(0.5f, 0.5f, 0.5f), NiPoint3(0.5f, 0.5f, -0.5f), NiPoint3(0.5f, -0.5f, 0.5f), NiPoint3(0.5f, -0.5f, -0.5f),
        NiPoint3(-0.5f, 0.5f, 0.5f), NiPoint3(-0.5f, 0.5f, -0.5f), NiPoint3(-0.5f, -0.5f, 0.5f), NiPoint3(-0.5f, -0.5f, -0.5f)};
    // Type location src: inferred.
    struct BoxTriangles { UInt16 m_ausIndices[36]; };  // Name src: inferred
    static const BoxTriangles s_kTriangles = {
        4, 6, 0, 0, 6, 2, 1, 3, 5, 5, 3, 7, 5, 7, 4, 4, 7, 6, 0, 2, 1, 1, 2, 3, 5, 4, 1, 1, 4, 0, 6, 7, 2, 2, 7, 3};
    NiPoint3* vertices = NiAlloc(NiPoint3, 8);
    for (int i = 0; i < 8; i++)
    {
        vertices[i].x = arExtents.x * s_akCorners[i].x;
        vertices[i].y = s_akCorners[i].y * arExtents.y;
        vertices[i].z = s_akCorners[i].z * arExtents.z;
    }
    NiColorA* colors = color ? new NiColorA[8] : 0;
    if (colors)
    {
        for (int i = 0; i < 8; i++)
            colors[i] = *color;
    }
    UInt16* indices = NiAlloc(UInt16, 36);
    *(BoxTriangles*)indices = s_kTriangles;
    NiTriShape* shape = new NiTriShape(8, vertices, 0, colors, 0, 0, NiGeometryData::NBT_METHOD_NONE, 12, indices);
    shape->CalculateNormals();
    return shape;
}

// Builds a sphere tri shape.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006FC010 XB1.2.1 0x825A8740 PC1.2 0x007B4C90 PC1.1 0x0076CAA0 PC1.0 0x0076CDA0 XB1.0 ?.
NiAVObject* BSTestObjects::CreateSphere(float afRadius, UInt32 aiSlices, UInt32 aiStacks, const NiColorA* apColor)
{
    NiNode* sphere = new NiNode(0);
    sphere->SetName("BSTestObjects Sphere");
        float drho = NI_PI / (float)aiStacks;
    float dtheta = (NI_PI + NI_PI) / (float)aiSlices;
    float ds = 1.0f / (float)aiSlices;
    float dt = 1.0f / (float)aiStacks;
    UInt32 arraySize = aiSlices + aiSlices + 2;
    NiPoint3* vertices = new NiPoint3[arraySize];
    NiPoint3* normals = new NiPoint3[arraySize];
    NiColorA* colors = apColor ? new NiColorA[arraySize] : 0;
    NiPoint2* textures = new NiPoint2[arraySize];
    UInt16* indices = new UInt16[aiSlices * 6];
    vertices[0] = NiPoint3(0.0f, 0.0f, afRadius);
    normals[0] = NiPoint3(0.0f, 0.0f, 1.0f);
    if (apColor)
        colors[0] = *apColor;
    textures[0] = NiPoint2(0.5f, 0.0f);
    UInt32 index = 1;
    SInt32 numIndices = 0;
    float s = 0.0f;
    float t = dt;
    for (UInt32 i = 0; i < aiSlices; i++)
    {
        float theta = i * dtheta;
            float x = -sin(theta) * sin(drho);
            float y = cos(theta);
            y *= sin(drho);
            float z = 1.0f * cos(drho);
            vertices[index] = NiPoint3(x * afRadius, y * afRadius, z * afRadius);
            normals[index] = NiPoint3(x * 1.0f, y * 1.0f, z * 1.0f);
        if (apColor)
            colors[index] = *apColor;
        textures[index] = NiPoint2(s, t);
        s = s + ds;
        index++;
        if (i > 0)
        {
            indices[numIndices++] = 0;
            indices[numIndices++] = (UInt16)(index - 2);
            indices[numIndices++] = (UInt16)(index - 1);
        }
    }
    indices[numIndices++] = 0;
    indices[numIndices++] = (UInt16)(index - 1);
    indices[numIndices++] = 1;
    UInt32 pole = index;
    vertices[index] = NiPoint3(0.0f, 0.0f, -afRadius);
    normals[index] = NiPoint3(0.0f, 0.0f, -1.0f);
    if (apColor)
        colors[index] = *apColor;
    textures[index] = NiPoint2(0.5f, 1.0f);
    index++;
    float rho = NI_PI - drho;
    s = 1.0f;
    t = 1.0f - dt;
    for (UInt32 i = aiSlices; i > 0; i--)
    {
        float theta = i == aiSlices ? 0.0f : i * dtheta;
            float x = -sin(theta) * sin(rho);
            float y = cos(theta) * sin(rho);
            float z = 1.0f * cos(rho);
            vertices[index] = NiPoint3(x * afRadius, y * afRadius, z * afRadius);
            normals[index] = NiPoint3(x * 1.0f, y * 1.0f, z * 1.0f);
        if (apColor)
            colors[index] = *apColor;
        textures[index] = NiPoint2(s, t);
        s = s - ds;
        index++;
        if (i != aiSlices)
        {
            indices[numIndices++] = (UInt16)pole;
            indices[numIndices++] = (UInt16)(index - 2);
            indices[numIndices++] = (UInt16)(index - 1);
        }
    }
    indices[numIndices++] = (UInt16)pole;
    indices[numIndices++] = (UInt16)(index - 1);
    indices[numIndices++] = (UInt16)(pole + 1);
    NiTriShape* caps = new NiTriShape((UInt16)index, vertices, normals, colors, textures, 1, NiGeometryData::NBT_METHOD_NONE, (UInt16)(numIndices / 3), indices);
    caps->CalculateNormals();
    sphere->AttachChild(caps, false);
    UInt32 rings = aiStacks - 2;
    UInt32 count = (aiSlices + aiSlices + 2) * rings;
    NiPoint3* stripVertices = new NiPoint3[count];
    NiPoint3* stripNormals = new NiPoint3[count];
    NiColorA* stripColors = 0;
    if (apColor)
        stripColors = new NiColorA[count];
    NiPoint2* stripUVs = new NiPoint2[count];
    UInt16* stripLengths = new UInt16[rings];
    UInt16* stripLists = new UInt16[count];
    UInt32 point = 0;
    t = 0.0f;
    for (UInt32 ring = 0; ring < rings; ring++)
    {
        float phi1 = (ring + 1) * drho;
        for (UInt32 i = 0; i <= aiSlices; i++)
        {
            float theta = i == aiSlices ? 0.0f : i * dtheta;
            float uCoord = i * ds;
            float x = -sin(theta) * sin(phi1);
            float y = cos(theta) * sin(phi1);
            float z = 1.0f * cos(phi1);
            stripVertices[point] = NiPoint3(x * afRadius, y * afRadius, z * afRadius);
            stripNormals[point] = NiPoint3(x * 1.0f, y * 1.0f, z * 1.0f);
            if (apColor)
                stripColors[point] = *apColor;
            stripUVs[point] = NiPoint2(uCoord, t);
            stripLists[point] = (UInt16)point;
            point++;
            x = -sin(theta) * sin(phi1 + drho);
            y = cos(theta) * sin(phi1 + drho);
            z = 1.0f * cos(phi1 + drho);
            stripVertices[point] = NiPoint3(x * afRadius, y * afRadius, z * afRadius);
            stripNormals[point] = NiPoint3(x * 1.0f, y * 1.0f, z * 1.0f);
            if (apColor)
                stripColors[point] = *apColor;
            stripUVs[point] = NiPoint2(uCoord, t + dt);
            stripLists[point] = (UInt16)point;
            point++;
        }
        stripLengths[ring] = (UInt16)(aiSlices + aiSlices + 2);
        t += dt;
    }
    NiTriStrips* strips = new NiTriStrips((UInt16)point, stripVertices, stripNormals, stripColors, stripUVs, 1,
        NiGeometryData::NBT_METHOD_NONE, (UInt16)(aiSlices * rings * 2), (UInt16)rings, stripLengths, stripLists);
    strips->CalculateNormals();
    sphere->AttachChild(strips, false);
    return sphere;
}

// Creates the debug coordinate jack (x, y and z axis lines).
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006FD1D0 XB1.2.1 0x825A9718 PC1.2 0x007B5E50 PC1.1 0x0076DA00 PC1.0 0x0076DD00 XB1.0 ?.
NiAVObject* BSTestObjects::CreateCoordinateJack(float afScale)
{
    NiPoint3* vertex = (NiPoint3*)FormHeap_Allocate(6 * sizeof(NiPoint3));
    NiPoint3 kPoint;
    kPoint.x = 0.0f;
    kPoint.y = 0.0f;
    kPoint.z = 0.0f;
    vertex[0] = kPoint;
    kPoint.x = afScale;
    kPoint.y = 0.0f;
    kPoint.z = 0.0f;
    vertex[1] = kPoint;
    kPoint.x = 0.0f;
    kPoint.y = 0.0f;
    kPoint.z = 0.0f;
    vertex[2] = kPoint;
    kPoint.x = 0.0f;
    kPoint.y = afScale;
    kPoint.z = 0.0f;
    vertex[3] = kPoint;
    kPoint.x = 0.0f;
    kPoint.y = 0.0f;
    kPoint.z = 0.0f;
    vertex[4] = kPoint;
    kPoint.x = 0.0f;
    kPoint.y = 0.0f;
    kPoint.z = afScale;
    vertex[5] = kPoint;
    NiColorA* color = new NiColorA[6];
    color[0] = g_akCoordinateJackColors[0];
    color[1] = g_akCoordinateJackColors[0];
    color[2] = g_akCoordinateJackColors[1];
    color[3] = g_akCoordinateJackColors[1];
    color[4] = g_akCoordinateJackColors[2];
    color[5] = g_akCoordinateJackColors[2];
    bool* pkConnect = (bool*)FormHeap_Allocate(6);
    pkConnect[0] = true;
    pkConnect[1] = false;
    pkConnect[2] = true;
    pkConnect[3] = false;
    pkConnect[4] = true;
    pkConnect[5] = false;
    NiLines* lines = new NiLines(6, vertex, color, 0, 0, NiGeometryData::NBT_METHOD_NONE, (UInt8*)pkConnect);
    lines->SetTranslate(NiPoint3::ZERO);
    lines->SetRotate(NiMatrix3::IDENTITY);
    lines->SetName("BSTestObjects Coordinate Jack");
    NiPointer<NiVertexColorProperty> vertexColor = new NiVertexColorProperty;
    vertexColor->SetSourceMode(NiVertexColorProperty::SOURCE_EMISSIVE);
    vertexColor->SetLightingMode(NiVertexColorProperty::LIGHTING_E);
    lines->AttachProperty(vertexColor);
    return lines;
}

// Creates a debug arrow along the direction.
// Name & args src: OR PDB.
// FUNCTION PC1.2.1 0x006FCDC0 XB1.2.1 0x825A9328 PC1.2 0x007B5A40 PC1.1 0x0076D5F0 PC1.0 0x0076D8F0 XB1.0 ?.
NiAVObject* BSTestObjects::CreateDirArrow(const NiPoint3& arDir, const NiColorA* apColor)
{
    NiPoint3 dir = arDir;
    float flength = dir.Length();
    if (flength < 8.0f)
    {
#if OBLIVION_VERSION < OBLIVION_1_2_0214
        dir = dir * (float)(8.0f / flength);
#else
        dir = dir * (float)(8.0 / flength);
#endif
        flength = dir.Length();
    }
    NiPoint3* vertex = (NiPoint3*)FormHeap_Allocate(5 * sizeof(NiPoint3));
    vertex[0] = NiPoint3(0.0f, 0.0f, 0.0f);
    NiPoint3 side = NiPoint3(dir).Perpendicular() * (flength * 0.15f);
    vertex[1] = dir;
    NiPoint3 base = dir * 0.75;
    vertex[2] = base + side;
    vertex[3] = dir;
    vertex[4] = base - side;
    NiColorA* color = new NiColorA[6];
    if (apColor)
    {
        color[0] = *apColor;
        color[1] = *apColor;
    }
    else
    {
        color[0] = g_akCoordinateJackColors[0];
        color[1] = g_akCoordinateJackColors[0];
    }
    NiColorA green(0.0f, 1.0f, 0.0f, 1.0f);
    color[2] = green;
    color[3] = green;
    color[4] = green;
    unsigned char* flag = (unsigned char*)FormHeap_Allocate(6);
    flag[0] = 1;
    flag[1] = 0;
    flag[2] = 1;
    flag[3] = 1;
    flag[4] = 0;
    NiLines* lines = new NiLines(5, vertex, color, 0, 0, NiGeometryData::NBT_METHOD_NONE, flag);
    lines->SetTranslate(NiPoint3::ZERO);
    lines->SetRotate(NiMatrix3::IDENTITY);
    lines->SetName("BSTestObjects DirArrow");
    return lines;
}
