// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/LibSpline_Source/IdvSpline.h).
//         Name: IdvSpline.h
//
//  *** INTERACTIVE DATA VISUALIZATION (IDV) PROPRIETARY INFORMATION ***
//
//      Copyright (c) 2001-2004 IDV, Inc.
//      All Rights Reserved.
//
//      IDV, Inc.
//      1233 Washington St. Suite 610
//      Columbia, SC 29201
//      Voice: (803) 799-1699
//      Fax:   (803) 931-0320
//      Web:   http://www.idvinc.com
//
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Interactive Data Visualization and may not 
//  be copied or disclosed except in accordance with the terms of that 
//  agreement.

#pragma once

#pragma warning (push,3)
#include "../LibVector_Source/IdvVector.h"
#include "SDK/FaceGen/matrixVT.hpp"
#include <vector>
#pragma warning (pop)

const unsigned int  c_nNumEvalPoints = 500;
const float         c_fEvalPointSpacing = 1.0f / (c_nNumEvalPoints - 1.0f);

///////////////////////////////////////////////////////////////////////  
//  class CIdvBezierSpline declaration

// Type location src: OR PDB.
// CLASS CIdvBezierSpline. Name src: SpeedTreeRT 1.6.0
class CIdvBezierSpline
{
    public:
        // Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00785BE0 XB1.2.1 ? PC1.2 0x00926F40 PC1.1 0x00936AA0 PC1.0 0x00936940 XB1.0 ?.
        CIdvBezierSpline( );
        CIdvBezierSpline(const std::string& strInput);
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        CIdvBezierSpline(const CIdvBezierSpline& cRight);
        // Args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00784B60 XB1.2.1 0x82697510 PC1.2 0x00925E50 PC1.1 0x00935900 PC1.0 0x009357A0 XB1.0 ?.
        ~CIdvBezierSpline( );

        // Name & args & locals src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 0x00784210 XB1.2.1 0x826969D8 PC1.2 0x00925380 PC1.1 0x009350E0 PC1.0 0x00934EF0 XB1.0 ?.
        float                   Evaluate(float fPercent) const;
        void                    Parse(const std::string& strInput);
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        std::string             Save(void) const;
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00784370 XB1.2.1 0x82696BC8 PC1.2 0x009254E0 PC1.1 0x00935200 PC1.0 0x00935010 XB1.0 ?.
        float                   ScaledVariance(float fPercent) const;

// Name & args src: SpeedTreeRT 1.6.0. Locals src: FNV PDB. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x00785D30 XB1.2.1 0x82699190 PC1.2 0x00927090 PC1.1 0x00936BF0 PC1.0 0x00936A90 XB1.0 ?.
static  void                    ClearCache(void);

    private:
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007860D0 XB1.2.1 0x826995C8 PC1.2 0x00927430 PC1.1 0x00936F80 PC1.0 0x00936E20 XB1.0 ?.
        void                    AddControlPoint(float afPoint[2], float afTangent[2], float fTangentLength);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (+,FaceGenAlloc<CVec>).
        // FUNCTION PC1.2.1 0x00786350 XB1.2.1 0x826997E0 PC1.2 0x009276B0 PC1.1 0x00937150 PC1.0 0x00936FF0 XB1.0 ?.
        void                    CreateEvenlySpacedPoints(unsigned int nNumPoints);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007844A0 XB1.2.1 0x82696CF8 PC1.2 0x00925610 PC1.1 0x009352F0 PC1.0 0x00935100 XB1.0 ?.
        CVec                    EvaluateRawPoint(float fPercent);
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x00783E70 XB1.2.1 0x82696808 PC1.2 0x00924FE0 PC1.1 0x00934CA0 PC1.0 0x00934B00 XB1.0 ?.
        CVec                    SplineInterpolate(const CVec& c1, const CVec& c2, const CVec& c3, const CVec& c4, float fFraction);

        float                   m_fMin;                         // minimum value returned when spline is evaluated. Name src: SpeedTreeRT 1.6.0
        float                   m_fMax;                         // maximum value returned when spline is evaluated. Name src: SpeedTreeRT 1.6.0
        float                   m_fVariance;                    // random amount of variance around true value. Name src: SpeedTreeRT 1.6.0

        // control points
        std::vector<CVec, FaceGenAlloc<CVec> > m_vControlPoints;               // x,y pairs of control points. Name src: SpeedTreeRT 1.6.0
        std::vector<CVec, FaceGenAlloc<CVec> > m_vControlPointTangents;        // x,y pairs of control point tangents. Name src: SpeedTreeRT 1.6.0
        std::vector<float, FaceGenAlloc<float> > m_vControlPointTangentLengths;  // control point tangent lengths. Name src: SpeedTreeRT 1.6.0

        std::vector<CVec, FaceGenAlloc<CVec> > m_vEvenlySpacedPoints;  // Name src: SpeedTreeRT 1.6.0
        std::vector<CVec, FaceGenAlloc<CVec> > m_vSplinePoints;  // Name src: SpeedTreeRT 1.6.0
};
