// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiMatrix3.h).
#ifndef GAMEBRYO_NIMATRIX3_H
#define GAMEBRYO_NIMATRIX3_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiPoint3.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS NiMatrix3. Name src: Gamebryo 1.2.2.6
class NiMatrix3
{
    friend class bhkNiCollisionObject;
public:
#ifdef XENON
    // FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
    NiMatrix3() { m_pEntry.m_afCol[0][3] = 0.0f; m_pEntry.m_afCol[1][3] = 0.0f; m_pEntry.m_afCol[2][3] = 0.0f; }
#else
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 - PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 -.
    NiMatrix3() {}
#endif
    // Name & args src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0070FCC0 XB1.2.1 ? PC1.2 0x008DB320 PC1.1 0x007168B0 PC1.0 0x00716B10 XB1.0 ?.
    NiMatrix3(const NiPoint3& col0, const NiPoint3& col1, const NiPoint3& col2);
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070FD80 XB1.2.1 0x826060C8 PC1.2 0x008DB3E0 PC1.1 0x00716980 PC1.0 0x00716BE0 XB1.0 ?.
    void MakeYRotation(float angle);
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x0070FFC0 XB1.2.1 ? PC1.2 0x008DB620 PC1.1 0x00716B90 PC1.0 0x00716DF0 XB1.0 ?.
    NiMatrix3 operator+(const NiMatrix3& mat) const;
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00710030 XB1.2.1 ? PC1.2 0x008DB690 PC1.1 0x00716C30 PC1.0 0x00716E90 XB1.0 ?.
    NiMatrix3 operator-(const NiMatrix3& mat) const;
    // Name & args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x0070FD10 XB1.2.1 ? PC1.2 0x008DB370 PC1.1 0x00716900 PC1.0 0x00716B60 XB1.0 ?.
    void MakeIdentity();
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070FDD0 XB1.2.1 0x82606158 PC1.2 0x008DB430 PC1.1 0x007169D0 PC1.0 0x00716C30 XB1.0 ?.
    void MakeZRotation(float angle);
    // Name src: Gamebryo 2.3.0.1. Args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00710580 XB1.2.1 0x82606D48 PC1.2 0x008DBBE0 PC1.1 0x00717230 PC1.0 0x00717490 XB1.0 ?.
    static void TransformVertices(const NiMatrix3& rot, const NiPoint3& trn, unsigned int uiVertexCount,
                                  const NiPoint3* pInVertex, NiPoint3* pOutVertex);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007107A0 XB1.2.1 ? PC1.2 0x008DBE00 PC1.1 0x00717450 PC1.0 0x007176B0 XB1.0 ?.
    static void TransformNormals(const NiMatrix3& rot, unsigned int uiNormalCount,
                                 const NiPoint3* pInNormal, NiPoint3* pOutNormal);
    // Tilt rotation.
    // Name src: Gamebryo 1.2.2.6. Args src: Gamebryo 2.3.0.1. Locals src: OR PDB. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070FD30 XB1.2.1 0x82606038 PC1.2 0x008DB390 PC1.1 0x00716930 PC1.0 0x00716B90 XB1.0 ?.
    void MakeXRotation(float angle);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007118E0 XB1.2.1 0x826079B8 PC1.2 0x008DCF40 PC1.1 0x007182C0 PC1.0 0x00718520 XB1.0 ?.
    void FromEulerAnglesZYX(float fZAngle, float fYAngle, float fXAngle);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00711580 XB1.2.1 0x82607778 PC1.2 0x008DCBE0 PC1.1 0x00717EC0 PC1.0 0x00718120 XB1.0 ?.
    void FromEulerAnglesXYZ(float fXAngle, float fYAngle, float fZAngle);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007116A0 XB1.2.1 ? PC1.2 0x008DCD00 PC1.1 0x00718010 PC1.0 0x00718270 XB1.0 ?.
    void FromEulerAnglesXZY(float fXAngle, float fZAngle, float fYAngle);
    // Name & args src: Gamebryo 1.2.2.6. Locals src: OR PDB. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007117C0 XB1.2.1 0x826078F8 PC1.2 0x008DCE20 PC1.1 0x00718160 PC1.0 0x007183C0 XB1.0 ?.
    void FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x0070FE20 XB1.2.1 0x826061E8 PC1.2 0x008DB480 PC1.1 0x00716A20 PC1.0 0x00716C80 XB1.0 ?.
    void MakeRotation(float angle, float x, float y, float z);
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void MakeRotation(float angle, const NiPoint3& axis)
    { MakeRotation(angle, axis.x, axis.y, axis.z); }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00711B90 XB1.2.1 0x82607D58 PC1.2 0x008DD1F0 PC1.1 0x007185B0 PC1.0 0x00718810 XB1.0 ?.
    void LoadBinary(NiStream& stream);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00711A00 XB1.2.1 ? PC1.2 0x008DD060 PC1.1 0x00718420 PC1.0 0x00718680 XB1.0 ?.
    void Snap();
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00711BF0 XB1.2.1 0x82607E10 PC1.2 0x008DD250 PC1.1 0x00718610 PC1.0 0x00718870 XB1.0 ?.
    void SaveBinary(NiStream& stream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: Gamebryo 2.3.0.1. Body src: Gamebryo 2.3.0.1 (verbatim).
    // FUNCTION PC1.2.1 0x00711A50 XB1.2.1 0x82607A78 PC1.2 0x008DD0B0 PC1.1 0x00718470 PC1.0 0x007186D0 XB1.0 ?.
    char* GetViewerString(const char* pPrefix) const;
    bool operator==(const NiMatrix3& mat) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool operator!=(const NiMatrix3& matrix) const { return !(*this == matrix); }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007101F0 XB1.2.1 ? PC1.2 0x008DB850 PC1.1 0x00716E60 PC1.0 0x007170C0 XB1.0 ?.
    NiPoint3 operator*(const NiPoint3& pt) const;
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x007100A0 XB1.2.1 ? PC1.2 0x008DB700 PC1.1 0x00716CD0 PC1.0 0x00716F30 XB1.0 ?.
    NiMatrix3 operator*(const NiMatrix3& mat) const;
    // Name src: Gamebryo 1.2.2.6. Locals src: OR PDB.
    // FUNCTION PC1.2.1 0x00710190 XB1.2.1 0x82606820 PC1.2 0x008DB7F0 PC1.1 0x00716DE0 PC1.0 0x00717040 XB1.0 ?.
    NiMatrix3 operator*(float fScalar) const;
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x00710400 XB1.2.1 0x82607C18 PC1.2 0x008DBA60 PC1.1 0x007170A0 PC1.0 0x00717300 XB1.0 ?.
    NiMatrix3 Transpose() const;
    // Name & locals src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x007103C0 XB1.2.1 0x82607B98 PC1.2 0x008DBA20 PC1.1 0x00717020 PC1.0 0x00717280 XB1.0 ?.
    NiMatrix3 Inverse() const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x007102B0 XB1.2.1 ? PC1.2 0x008DB910 PC1.1 0x00716F20 PC1.0 0x00717180 XB1.0 ?.
    bool Inverse(NiMatrix3& inv) const;
    void EigenSolveSymmetric(float eigenvalue[3], NiPoint3 eigenvector[3]);

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline float GetEntry(size_t uiRow, size_t uiCol) const { return m_pEntry[uiRow][uiCol]; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void GetCol(size_t uiCol, NiPoint3& col) const
    {
        col.x = m_pEntry[0][uiCol];
        col.y = m_pEntry[1][uiCol];
        col.z = m_pEntry[2][uiCol];
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void SetCol(size_t uiCol, const NiPoint3& col)
    {
        m_pEntry[0][uiCol] = col.x;
        m_pEntry[1][uiCol] = col.y;
        m_pEntry[2][uiCol] = col.z;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void SetCol(size_t uiCol, float f0, float f1, float f2)
    {
        m_pEntry[0][uiCol] = f0;
        m_pEntry[1][uiCol] = f1;
        m_pEntry[2][uiCol] = f2;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void GetRow(size_t uiRow, NiPoint3& row) const
    {
        row.x = m_pEntry[uiRow][0];
        row.y = m_pEntry[uiRow][1];
        row.z = m_pEntry[uiRow][2];
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void SetRow(size_t uiRow, const NiPoint3& row)
    {
        m_pEntry[uiRow][0] = row.x;
        m_pEntry[uiRow][1] = row.y;
        m_pEntry[uiRow][2] = row.z;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void GetRow(size_t uiRow, float& f0, float& f1, float& f2) const
    {
        f0 = m_pEntry[uiRow][0];
        f1 = m_pEntry[uiRow][1];
        f2 = m_pEntry[uiRow][2];
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void SetRow(size_t uiRow, float f0, float f1, float f2)
    {
        m_pEntry[uiRow][0] = f0;
        m_pEntry[uiRow][1] = f1;
        m_pEntry[uiRow][2] = f2;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void GetRow(size_t uiRow, float* pRow) const
    {
        pRow[0] = m_pEntry[uiRow][0];
        pRow[1] = m_pEntry[uiRow][1];
        pRow[2] = m_pEntry[uiRow][2];
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void SetRow(size_t uiRow, const float* pRow)
    {
        m_pEntry[uiRow][0] = pRow[0];
        m_pEntry[uiRow][1] = pRow[1];
        m_pEntry[uiRow][2] = pRow[2];
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void GetCol(size_t uiCol, float& f0, float& f1, float& f2) const
    {
        f0 = m_pEntry[0][uiCol];
        f1 = m_pEntry[1][uiCol];
        f2 = m_pEntry[2][uiCol];
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void GetCol(size_t uiCol, float* pCol) const
    {
        pCol[0] = m_pEntry[0][uiCol];
        pCol[1] = m_pEntry[1][uiCol];
        pCol[2] = m_pEntry[2][uiCol];
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void SetCol(size_t uiCol, const float* pCol)
    {
        m_pEntry[0][uiCol] = pCol[0];
        m_pEntry[1][uiCol] = pCol[1];
        m_pEntry[2][uiCol] = pCol[2];
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void SetEntry(size_t uiRow, size_t uiCol, float entry)
    { m_pEntry[uiRow][uiCol] = entry; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    inline void MakeZero()
    {
        for (size_t r = 0; r < 3; r++)
            for (size_t c = 0; c < 3; c++)
                m_pEntry[r][c] = 0.0f;
    }
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00710490 XB1.2.1 0x82606BC8 PC1.2 0x008DBAF0 PC1.1 0x00717120 PC1.0 0x00717380 XB1.0 ?.
    NiMatrix3 TransposeTimes(
        const NiMatrix3& mat) const;

protected:
#ifdef XENON
    // Xenon lanes are 16 bytes. Unlike 2.3 there is no align(16): Xbox.
    // NiAVObject transforms are 0x40 apart at 0x30/0x70 and NiGeometry members follow the unpadded NiAVObject at C4.
    // Type location src: inferred.
    struct ColumnMajor
    {
        // Type location src: inferred.
        struct Row
        {
            float* m_pfRow;  // Name src: inferred
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
            float& operator[](size_t uiCol) const { return m_pfRow[uiCol * 4]; }
        };
        // Type location src: inferred.
        struct ConstRow
        {
            const float* m_pfRow;  // Name src: inferred
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
            const float& operator[](size_t uiCol) const { return m_pfRow[uiCol * 4]; }
        };
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
        Row operator[](size_t uiRow) { Row kRow = { &m_afCol[0][uiRow] }; return kRow; }
// Name src: inferred.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 - PC1.0 - XB1.0 ?.
        ConstRow operator[](size_t uiRow) const { ConstRow kRow = { &m_afCol[0][uiRow] }; return kRow; }
        float m_afCol[3][4];  // Name src: inferred
    } m_pEntry;
#else
    float m_pEntry[3][3];  // Name src: Gamebryo 1.2.2.6
#endif
public:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00711300 XB1.2.1 0x826075C8 PC1.2 0x008DC960 PC1.1 0x00717CA0 PC1.0 0x00717F00 XB1.0 ?.
    bool ToEulerAnglesXYZ(float& rfXAngle, float& rfYAngle, float& rfZAngle) const;
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00711440 XB1.2.1 0x826076A0 PC1.2 0x008DCAA0 PC1.1 0x00717DB0 PC1.0 0x00718010 XB1.0 ?.
    bool ToEulerAnglesZXY(float& rfZAngle, float& rfXAngle, float& rfYAngle) const;

protected:
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00710990 XB1.2.1 ? PC1.2 0x008DBFF0 PC1.1 0x00717640 PC1.0 0x007178A0 XB1.0 ?.
    bool Tridiagonal(float afDiag[3], float afSubd[2]);
    // Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
    // FUNCTION PC1.2.1 0x00710B00 XB1.2.1 ? PC1.2 0x008DC160 PC1.1 0x00717760 PC1.0 0x007179C0 XB1.0 ?.
    bool QLAlgorithm(float afDiag[3], float afSubd[2]);
public:
    // GLOBAL PC1.2.1 0x00B26DC4 XB1.2.1 0x82A4FEBC PC1.2 0x00B2D9E4 PC1.1 0x00AE6120 PC1.0 0x00AD0B10 XB1.0 ?. Name src: Gamebryo 1.2.2.6
    static const NiMatrix3 IDENTITY;
    // GLOBAL PC1.2.1 0x00B3FADC XB1.2.1 0x82A85480 PC1.2 0x00BA49DC PC1.1 0x00B62384 PC1.0 0x00B48704 XB1.0 ?. Name src: OR PDB
    static const NiMatrix3 ZERO;
};

// Identity matrix.

#ifdef XENON
// Xbox: 16-byte NiMatrix3 rows make each NiTransform 0xC bytes larger.
#else
#endif

// Name src: EXE. Args src: OR PDB. Locals src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x00710250 XB1.2.1 ? PC1.2 0x008DB8B0 PC1.1 0x00716EC0 PC1.0 0x00717120 XB1.0 ?.
NiPoint3 operator*(const NiPoint3& point,
    const NiMatrix3& matrix);

#endif
