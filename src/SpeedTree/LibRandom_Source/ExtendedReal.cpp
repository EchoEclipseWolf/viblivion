// File src: SpeedTreeRT (source/SourceCode/LibRandom_Source/ExtendedReal.cpp).
//         Name: ExtendedReal.cpp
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
//  Original random library code was supplied by Robert Davies of Statistics
//  Research Associates, Ltd. of Wellington, New Zealand.  Their corporate
//  URL is http://www.statsresearch.co.nz/
//
//  All modifications to their software is supplied under the terms of a
//  license agreement or nondisclosure agreement with Interactive Data
//  Visualization and may not be copied or disclosed except in accordance with
//  the terms of that agreement.

#include <fstream>
#include <locale>
#include <new>
#include "SpeedTree/LibRandom_Source/ExtendedReal.h"
#include <stdexcept>
#include <streambuf>
#include <string>
using namespace std;

///////////////////////////////////////////////////////////////////////  
//  ExtReal::operator+ definition
//

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
ExtReal ExtReal::operator+(const ExtReal& er) const
{
   if (c == Finite && er.c == Finite)
       return ExtReal(value+er.value);
   if (c == Missing || er.c == Missing)
       return ExtReal(Missing);
   if (c == Indefinite || er.c == Indefinite)
       return ExtReal(Indefinite);
   if (c == PlusInfinity)
   {
      if (er.c == MinusInfinity)
          return ExtReal(Indefinite);
      return *this;
   }
   if (c == MinusInfinity)
   {
      if (er.c == PlusInfinity)
          return ExtReal(Indefinite);
      return *this;
   }

   return er;
}

///////////////////////////////////////////////////////////////////////  
//  ExtReal::operator- definition
//

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
ExtReal ExtReal::operator-(const ExtReal& er) const
{
   if (c == Finite && er.c == Finite)
       return ExtReal(value-er.value);
   if (c == Missing || er.c == Missing)
       return ExtReal(Missing);
   if (c == Indefinite || er.c == Indefinite)
       return ExtReal(Indefinite);
   if (c == PlusInfinity)
   {
      if (er.c == PlusInfinity)
          return ExtReal(Indefinite);
      return *this;
   }
   if (c == MinusInfinity)
   {
      if (er.c == MinusInfinity)
          return ExtReal(Indefinite);
      return *this;
   }

   return er;
}

///////////////////////////////////////////////////////////////////////  
//  ExtReal::operator* definition
//

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
ExtReal ExtReal::operator*(const ExtReal& er) const
{
   if (c == Finite && er.c == Finite)
       return ExtReal(value*er.value);
   if (c == Missing || er.c == Missing)
       return ExtReal(Missing);
   if (c == Indefinite || er.c == Indefinite)
       return ExtReal(Indefinite);
   if (c == Finite)
   {
      if (value == 0.0)
          return ExtReal(Indefinite);
      if (value>0.0)
          return er;

      return (-er);
   }
   if (er.c == Finite)
   {
      if (er.value == 0.0)
          return ExtReal(Indefinite);
      if (er.value>0.0)
          return *this;

      return -(*this);
   }
   if (c == PlusInfinity)
       return er;

   return (-er);
}

///////////////////////////////////////////////////////////////////////  
//  ExtReal::operator- definition
//

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
ExtReal ExtReal::operator-() const
{
   switch (c)
   {
      case Finite:        return ExtReal(-value);
      case PlusInfinity:  return ExtReal(MinusInfinity);
      case MinusInfinity: return ExtReal(PlusInfinity);
      case Indefinite:    return ExtReal(Indefinite);
      case Missing:       return ExtReal(Missing);
   }

   return 0.0;
}

///////////////////////////////////////////////////////////////////////  
//  ExtReal::operator<< definition
//

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
ostream& operator<<(ostream& os, const ExtReal& er)
{
   switch (er.c)
   {
      case Finite:        os << er.value;         break;
      case PlusInfinity:  os << "plus-infinity";  break;
      case MinusInfinity: os << "minus-infinity"; break;
      case Indefinite:    os << "indefinite";     break;
      case Missing:       os << "missing";        break;
   }

   return os;
}

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x006F6E60 XB1.2.1 ? PC1.2 0x0092FDC0 PC1.1 0x0093EA40 PC1.0 0x0093E8E0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F6F00 XB1.2.1 ? PC1.2 0x00954760 PC1.1 - PC1.0 - XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F6F20 XB1.2.1 ? PC1.2 0x00930200 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F6F40 XB1.2.1 ? PC1.2 0x00954780 PC1.1 0x0095DF90 PC1.0 0x0095DDF0 XB1.0 ?.

// Name src: EXE.
// FUNCTION PC1.2.1 0x006F7020 XB1.2.1 ? PC1.2 0x00954860 PC1.1 0x0095E330 PC1.0 0x0095E190 XB1.0 ?.

// FUNCTION PC1.2.1 0x006F6EA0 XB1.2.1 ? PC1.2 0x00954700 PC1.1 0x0095DF60 PC1.0 0x0095DDC0 XB1.0 ?.

// FUNCTION PC1.2.1 0x006F6EB0 XB1.2.1 ? PC1.2 0x00954710 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// FUNCTION PC1.2.1 0x006F6EB0 XB1.2.1 ? PC1.2 0x00954710 PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.

// FUNCTION PC1.2.1 0x006F6FA0 XB1.2.1 0x825A1188 PC1.2 0x009547E0 PC1.1 0x0095E2C0 PC1.0 0x0095E120 XB1.0 ?.

// 1.0/1.1 unfolded template copies.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0095DF40 PC1.0 0x0095DDA0 XB1.0 ?.

// 1.0/1.1 copies of inline and template functions this file compiled, kept unfolded.
// FUNCTION PC1.2.1 - XB1.2.1 ? PC1.2 - PC1.1 0x0095DF30 PC1.0 ? XB1.0 ?.
