// The D3DX math subset the engine uses (types, operators and functions with D3DX's names and row-vector
// conventions), so nothing needs d3dx9 or the DirectX SDK.
#pragma once

#include "RHI/D3D9Defs.h"

#include <math.h>
#include <string.h>
#include <float.h>

struct D3DXVECTOR3 : public D3DVECTOR
{
    D3DXVECTOR3() {}
    D3DXVECTOR3(const float* p) { x = p[0], y = p[1], z = p[2]; }
    D3DXVECTOR3(const D3DVECTOR& v) { x = v.x, y = v.y, z = v.z; }
    D3DXVECTOR3(float fx, float fy, float fz) { x = fx, y = fy, z = fz; }
    operator float*() { return &x; }
    operator const float*() const { return &x; }
    D3DXVECTOR3& operator+=(const D3DXVECTOR3& v) { x += v.x, y += v.y, z += v.z; return *this; }
    D3DXVECTOR3& operator-=(const D3DXVECTOR3& v) { x -= v.x, y -= v.y, z -= v.z; return *this; }
    D3DXVECTOR3& operator*=(float f) { x *= f, y *= f, z *= f; return *this; }
    D3DXVECTOR3& operator/=(float f) { float r = 1.0f / f; x *= r, y *= r, z *= r; return *this; }
    D3DXVECTOR3 operator+() const { return *this; }
    D3DXVECTOR3 operator-() const { return D3DXVECTOR3(-x, -y, -z); }
    D3DXVECTOR3 operator+(const D3DXVECTOR3& v) const { return D3DXVECTOR3(x + v.x, y + v.y, z + v.z); }
    D3DXVECTOR3 operator-(const D3DXVECTOR3& v) const { return D3DXVECTOR3(x - v.x, y - v.y, z - v.z); }
    D3DXVECTOR3 operator*(float f) const { return D3DXVECTOR3(x * f, y * f, z * f); }
    D3DXVECTOR3 operator/(float f) const { float r = 1.0f / f; return D3DXVECTOR3(x * r, y * r, z * r); }
    friend D3DXVECTOR3 operator*(float f, const D3DXVECTOR3& v) { return v * f; }
    bool operator==(const D3DXVECTOR3& v) const { return x == v.x && y == v.y && z == v.z; }
    bool operator!=(const D3DXVECTOR3& v) const { return !(*this == v); }
};

struct D3DXVECTOR4
{
    float x, y, z, w;
    D3DXVECTOR4() {}
    D3DXVECTOR4(const float* p) { x = p[0], y = p[1], z = p[2], w = p[3]; }
    D3DXVECTOR4(const D3DVECTOR& v, float fw) { x = v.x, y = v.y, z = v.z, w = fw; }
    D3DXVECTOR4(float fx, float fy, float fz, float fw) { x = fx, y = fy, z = fz, w = fw; }
    operator float*() { return &x; }
    operator const float*() const { return &x; }
    D3DXVECTOR4& operator+=(const D3DXVECTOR4& v) { x += v.x, y += v.y, z += v.z, w += v.w; return *this; }
    D3DXVECTOR4& operator-=(const D3DXVECTOR4& v) { x -= v.x, y -= v.y, z -= v.z, w -= v.w; return *this; }
    D3DXVECTOR4& operator*=(float f) { x *= f, y *= f, z *= f, w *= f; return *this; }
    D3DXVECTOR4& operator/=(float f) { float r = 1.0f / f; x *= r, y *= r, z *= r, w *= r; return *this; }
    D3DXVECTOR4 operator+() const { return *this; }
    D3DXVECTOR4 operator-() const { return D3DXVECTOR4(-x, -y, -z, -w); }
    D3DXVECTOR4 operator+(const D3DXVECTOR4& v) const { return D3DXVECTOR4(x + v.x, y + v.y, z + v.z, w + v.w); }
    D3DXVECTOR4 operator-(const D3DXVECTOR4& v) const { return D3DXVECTOR4(x - v.x, y - v.y, z - v.z, w - v.w); }
    D3DXVECTOR4 operator*(float f) const { return D3DXVECTOR4(x * f, y * f, z * f, w * f); }
    D3DXVECTOR4 operator/(float f) const { float r = 1.0f / f; return D3DXVECTOR4(x * r, y * r, z * r, w * r); }
    friend D3DXVECTOR4 operator*(float f, const D3DXVECTOR4& v) { return v * f; }
    bool operator==(const D3DXVECTOR4& v) const { return x == v.x && y == v.y && z == v.z && w == v.w; }
    bool operator!=(const D3DXVECTOR4& v) const { return !(*this == v); }
};

struct D3DXPLANE
{
    float a, b, c, d;
    D3DXPLANE() {}
    D3DXPLANE(const float* p) { a = p[0], b = p[1], c = p[2], d = p[3]; }
    D3DXPLANE(float fa, float fb, float fc, float fd) { a = fa, b = fb, c = fc, d = fd; }
    operator float*() { return &a; }
    operator const float*() const { return &a; }
};

struct D3DXMATRIX : public D3DMATRIX
{
    D3DXMATRIX() {}
    D3DXMATRIX(const float* p) { memcpy(&_11, p, sizeof(D3DMATRIX)); }
    D3DXMATRIX(const D3DMATRIX& m) { memcpy(&_11, &m, sizeof(D3DMATRIX)); }
    D3DXMATRIX(float f11, float f12, float f13, float f14, float f21, float f22, float f23, float f24, float f31,
               float f32, float f33, float f34, float f41, float f42, float f43, float f44)
    {
        _11 = f11, _12 = f12, _13 = f13, _14 = f14, _21 = f21, _22 = f22, _23 = f23, _24 = f24;
        _31 = f31, _32 = f32, _33 = f33, _34 = f34, _41 = f41, _42 = f42, _43 = f43, _44 = f44;
    }
    float& operator()(unsigned r, unsigned c) { return m[r][c]; }
    float operator()(unsigned r, unsigned c) const { return m[r][c]; }
    operator float*() { return &_11; }
    operator const float*() const { return &_11; }
    D3DXMATRIX& operator*=(const D3DXMATRIX& o);
    D3DXMATRIX& operator+=(const D3DXMATRIX& o) { for (int i = 0; i < 16; i++) (&_11)[i] += (&o._11)[i]; return *this; }
    D3DXMATRIX& operator-=(const D3DXMATRIX& o) { for (int i = 0; i < 16; i++) (&_11)[i] -= (&o._11)[i]; return *this; }
    D3DXMATRIX& operator*=(float f) { for (int i = 0; i < 16; i++) (&_11)[i] *= f; return *this; }
    D3DXMATRIX& operator/=(float f) { return *this *= 1.0f / f; }
    D3DXMATRIX operator+() const { return *this; }
    D3DXMATRIX operator-() const { D3DXMATRIX r(*this); return r *= -1.0f; }
    D3DXMATRIX operator*(const D3DXMATRIX& o) const { D3DXMATRIX r(*this); return r *= o; }
    D3DXMATRIX operator+(const D3DXMATRIX& o) const { D3DXMATRIX r(*this); return r += o; }
    D3DXMATRIX operator-(const D3DXMATRIX& o) const { D3DXMATRIX r(*this); return r -= o; }
    D3DXMATRIX operator*(float f) const { D3DXMATRIX r(*this); return r *= f; }
    D3DXMATRIX operator/(float f) const { D3DXMATRIX r(*this); return r /= f; }
    friend D3DXMATRIX operator*(float f, const D3DXMATRIX& m) { return m * f; }
    bool operator==(const D3DXMATRIX& o) const { return memcmp(&_11, &o._11, sizeof(D3DMATRIX)) == 0; }
    bool operator!=(const D3DXMATRIX& o) const { return !(*this == o); }
};

typedef __declspec(align(16)) D3DXMATRIX D3DXMATRIXA16;

inline D3DXMATRIX* D3DXMatrixIdentity(D3DXMATRIX* o)
{
    memset(o, 0, sizeof(*o));
    o->_11 = o->_22 = o->_33 = o->_44 = 1.0f;
    return o;
}

// o = a * b (row vectors: a is applied first). o may alias a or b.
inline D3DXMATRIX* D3DXMatrixMultiply(D3DXMATRIX* o, const D3DXMATRIX* a, const D3DXMATRIX* b)
{
    D3DXMATRIX r;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            r.m[i][j] = a->m[i][0] * b->m[0][j] + a->m[i][1] * b->m[1][j] + a->m[i][2] * b->m[2][j] + a->m[i][3] * b->m[3][j];
    *o = r;
    return o;
}

inline D3DXMATRIX& D3DXMATRIX::operator*=(const D3DXMATRIX& o)
{
    D3DXMatrixMultiply(this, this, &o);
    return *this;
}

inline D3DXMATRIX* D3DXMatrixTranspose(D3DXMATRIX* o, const D3DXMATRIX* a)
{
    D3DXMATRIX r;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            r.m[i][j] = a->m[j][i];
    *o = r;
    return o;
}

// General inverse (cofactors); null and o unchanged when the matrix is singular.
inline D3DXMATRIX* D3DXMatrixInverse(D3DXMATRIX* o, float* pDeterminant, const D3DXMATRIX* a)
{
    const float* m = &a->_11;
    float inv[16];
    inv[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10];
    inv[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10];
    inv[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9];
    inv[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
    inv[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10];
    inv[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10];
    inv[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9];
    inv[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
    inv[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6];
    inv[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6];
    inv[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5];
    inv[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
    inv[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6];
    inv[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6];
    inv[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5];
    inv[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];
    float det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
    if (pDeterminant)
        *pDeterminant = det;
    if (det == 0.0f)
        return 0;
    float r = 1.0f / det;
    for (int i = 0; i < 16; i++)
        (&o->_11)[i] = inv[i] * r;
    return o;
}

// Roll (z), then pitch (x), then yaw (y).
inline D3DXMATRIX* D3DXMatrixRotationYawPitchRoll(D3DXMATRIX* o, float yaw, float pitch, float roll)
{
    float sy = sinf(yaw), cy = cosf(yaw), sp = sinf(pitch), cp = cosf(pitch), sr = sinf(roll), cr = cosf(roll);
    D3DXMATRIX z(cr, sr, 0, 0, -sr, cr, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1);
    D3DXMATRIX x(1, 0, 0, 0, 0, cp, sp, 0, 0, -sp, cp, 0, 0, 0, 0, 1);
    D3DXMATRIX y(cy, 0, -sy, 0, 0, 1, 0, 0, sy, 0, cy, 0, 0, 0, 0, 1);
    *o = z * x * y;
    return o;
}

inline D3DXVECTOR3* D3DXVec3Normalize(D3DXVECTOR3* o, const D3DXVECTOR3* v)
{
    float l = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    if (l == 0.0f)
        *o = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
    else
        *o = *v / l;
    return o;
}

// (x, y, z, 1) * m, divided by w.
inline D3DXVECTOR3* D3DXVec3TransformCoord(D3DXVECTOR3* o, const D3DXVECTOR3* v, const D3DXMATRIX* m)
{
    float x = v->x * m->_11 + v->y * m->_21 + v->z * m->_31 + m->_41;
    float y = v->x * m->_12 + v->y * m->_22 + v->z * m->_32 + m->_42;
    float z = v->x * m->_13 + v->y * m->_23 + v->z * m->_33 + m->_43;
    float w = v->x * m->_14 + v->y * m->_24 + v->z * m->_34 + m->_44;
    float r = w != 0.0f ? 1.0f / w : 0.0f;
    *o = D3DXVECTOR3(x * r, y * r, z * r);
    return o;
}

// (x, y, z, 0) * m.
inline D3DXVECTOR3* D3DXVec3TransformNormal(D3DXVECTOR3* o, const D3DXVECTOR3* v, const D3DXMATRIX* m)
{
    float x = v->x * m->_11 + v->y * m->_21 + v->z * m->_31;
    float y = v->x * m->_12 + v->y * m->_22 + v->z * m->_32;
    float z = v->x * m->_13 + v->y * m->_23 + v->z * m->_33;
    *o = D3DXVECTOR3(x, y, z);
    return o;
}

inline D3DXVECTOR4* D3DXVec4Transform(D3DXVECTOR4* o, const D3DXVECTOR4* v, const D3DXMATRIX* m)
{
    float x = v->x * m->_11 + v->y * m->_21 + v->z * m->_31 + v->w * m->_41;
    float y = v->x * m->_12 + v->y * m->_22 + v->z * m->_32 + v->w * m->_42;
    float z = v->x * m->_13 + v->y * m->_23 + v->z * m->_33 + v->w * m->_43;
    float w = v->x * m->_14 + v->y * m->_24 + v->z * m->_34 + v->w * m->_44;
    *o = D3DXVECTOR4(x, y, z, w);
    return o;
}

inline D3DXVECTOR4* D3DXVec4Scale(D3DXVECTOR4* o, const D3DXVECTOR4* v, float s)
{
    *o = *v * s;
    return o;
}

inline D3DXPLANE* D3DXPlaneNormalize(D3DXPLANE* o, const D3DXPLANE* p)
{
    float l = sqrtf(p->a * p->a + p->b * p->b + p->c * p->c);
    float r = l != 0.0f ? 1.0f / l : 0.0f;
    *o = D3DXPLANE(p->a * r, p->b * r, p->c * r, p->d * r);
    return o;
}

// p * m; m is the inverse transpose of the point transform.
inline D3DXPLANE* D3DXPlaneTransform(D3DXPLANE* o, const D3DXPLANE* p, const D3DXMATRIX* m)
{
    D3DXVECTOR4 v(p->a, p->b, p->c, p->d);
    D3DXVec4Transform(&v, &v, m);
    *o = D3DXPLANE(v.x, v.y, v.z, v.w);
    return o;
}

// D3DX shader types kept for engine structure layouts (BSShader, Gamebryo's HLSL shader classes). There is no
// run-time shader compiler or constant table: shaders come precompiled from the shader package.
typedef const char* D3DXHANDLE;
struct D3DXMACRO
{
    const char* Name;
    const char* Definition;
};
enum D3DXINCLUDE_TYPE
{
    D3DXINC_LOCAL,
    D3DXINC_SYSTEM,
};
struct ID3DXInclude
{
    virtual HRESULT __stdcall Open(D3DXINCLUDE_TYPE eType, const char* pFileName, const void* pParentData,
                                   const void** ppData, UINT* pBytes) = 0;
    virtual HRESULT __stdcall Close(const void* pData) = 0;
};
struct ID3DXConstantTable  // never created; Gamebryo only releases it
{
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
};
typedef ID3DXConstantTable* LPD3DXCONSTANTTABLE;
struct ID3DXBuffer
{
    virtual ULONG __stdcall AddRef() = 0;
    virtual ULONG __stdcall Release() = 0;
    virtual void* __stdcall GetBufferPointer() = 0;
    virtual DWORD __stdcall GetBufferSize() = 0;
};
typedef ID3DXBuffer* LPD3DXBUFFER;

// BSShader's HLSL fallback (a shader missing from the package) calls this; without a compiler it fails.
inline HRESULT D3DXCompileShader(const char*, UINT, const D3DXMACRO*, ID3DXInclude*, const char*, const char*, DWORD,
                                 ID3DXBuffer** ppShader, ID3DXBuffer** ppErrors, ID3DXConstantTable** ppTable)
{
    if (ppShader)
        *ppShader = 0;
    if (ppErrors)
        *ppErrors = 0;
    if (ppTable)
        *ppTable = 0;
    return E_NOTIMPL;
}
