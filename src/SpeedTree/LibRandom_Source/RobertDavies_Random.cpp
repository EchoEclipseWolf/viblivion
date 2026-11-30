// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/LibRandom_Source/RobertDavies_Random.cpp).
//         Name: RobertDavies_Random.cpp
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

#include <cmath>
#include "SpeedTree/LibRandom_Source/RobertDavies_Random.h"
using namespace std;

// static variables

double Random::seed;
Real Random::Buffer[128];
Real Normal::Nxi;
Real* Normal::Nsx;
Real* Normal::Nsfx;
long Normal::count = 0;

// utility functions

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline Real     square(Real x)              { return x * x; }
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline ExtReal  square(const ExtReal& x)    { return x * x; }

///////////////////////////////////////////////////////////////////////  
//  Random::Raw definition
//
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A6CD0 XB1.2.1 0x826BEEC8 PC1.2 0x00948C30 PC1.1 0x00953FE0 PC1.0 0x00953DD0 XB1.0 ?.
Real Random::Raw( )
{
   long iseed = (long) seed;
   long hi = iseed / 127773L;                 // integer division
   long lo = iseed - hi * 127773L;            // modulo
   iseed = 16807 * lo - 2836 * hi;
   if (iseed <= 0)
       iseed += 2147483647L;
   seed = (double)iseed;
   
   return float(seed) * 4.656612875e-10f;
}

///////////////////////////////////////////////////////////////////////  
//  Random::Density definition
//

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 F0x0060D0B0 XB1.2.1 ? PC1.2 F0x006F0930 PC1.1 F0x005FCA30 PC1.0 F0x00759980 XB1.0 ?.
Real Random::Density(Real) const
{
    return 0.0;
}

///////////////////////////////////////////////////////////////////////  
//  Random::DoNothing definition
//

#ifdef _MSC_VER
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static void DoNothing(int)
{
}
#endif

///////////////////////////////////////////////////////////////////////  
//  Random::Next definition
//
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A6FD0 XB1.2.1 0x826BF260 PC1.2 0x00948F30 PC1.1 0x00954240 PC1.0 0x00954030 XB1.0 ?.
Real Random::Next( )
{
   if (!seed)
      throw(logic_error("Random number generator not initialised"));

   int i = (int) (Raw( ) * 128);               // 0 <= i < 128
#ifdef _MSC_VER
   DoNothing(i);
   DoNothing(i);
#endif
   Real f = Buffer[i]; Buffer[i] = Raw();  // Microsoft release gets this wrong

   return f;
}

///////////////////////////////////////////////////////////////////////  
//  Random::Get definition
//

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
double Random::Get( )
{
    return seed/2147483648L;
}

///////////////////////////////////////////////////////////////////////  
//  Random::GetSeed definition
//

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
long Random::GetSeed( )
{
    return static_cast<long>(seed);
}

///////////////////////////////////////////////////////////////////////  
//  Random::load definition
//

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void Random::load(int*, Real*, Random**)
{
    throw(logic_error("Newran: illegal combination"));
}

///////////////////////////////////////////////////////////////////////  
//  Random::Set definition
//

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
void Random::Set(double s)
{
   if (s >= 1.0 || s <= 0.0)
      throw(logic_error("Newran: seed out of range"));

   seed = (long)(s*2147483648L);
   for (int i = 0; i < 128; i++)
       Buffer[i] = Raw();
}

///////////////////////////////////////////////////////////////////////  
//  Random::SetLong definition
//
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A6D30 XB1.2.1 ? PC1.2 0x00948C90 PC1.1 0x00954030 PC1.0 0x00953E20 XB1.0 ?.
void Random::SetLong(long s)
{
    seed = s;
    for (int i = 0; i < 128; i++)
        Buffer[i] = Raw();
}

///////////////////////////////////////////////////////////////////////  
//  PosGen::PosGen definition
//

// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
PosGen::PosGen( )
{
   NotReady = true;
   xi = 0.0f;
   sx = NULL;
   sfx = NULL;
   //lint -esym(613,PosGen::sx)
   //lint -esym(613,PosGen::sfx)
}

///////////////////////////////////////////////////////////////////////  
//  PosGen::~PosGen definition
// Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A6DD0 XB1.2.1 ? PC1.2 0x00948D30 PC1.1 0x009540C0 PC1.0 0x00953EB0 XB1.0 ?.
PosGen::~PosGen()
{
   if (!NotReady)
   {
        delete[] sx;
        delete[] sfx;
   }
}

///////////////////////////////////////////////////////////////////////  
//  PosGen::Build definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A71D0 XB1.2.1 0x826BF518 PC1.2 0x00949130 PC1.1 0x00954490 PC1.0 0x00954280 XB1.0 ?.
void PosGen::Build(bool sym)
{
    NotReady = false;
    sx = new Real[60];
    sfx = new Real[60];

    Real sxi = 0.0f;
    Real inc = sym ? 0.01f : 0.02f;
	int i;
    for (i = 0; i < 60; i++)
    {
      sx[i] = sxi;
      Real f1 = Density(sxi);
      sfx[i] = f1;
      if (f1 <= 0.0)
          goto L20;
      sxi += inc / f1;
    }
    throw(runtime_error("Newran: area too large"));

L20:
    if (i < 50)
       throw(runtime_error("Newran: area too small"));
    xi = sym ? 2.0f * i : i;

    return;
}

///////////////////////////////////////////////////////////////////////  
//  PosGen::Next definition
//
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A73A0 XB1.2.1 0x826BF720 PC1.2 0x00949300 PC1.1 0x00954640 PC1.0 0x00954430 XB1.0 ?.
Real PosGen::Next( )
{
    Real ak,y;
    int ir;

    if (NotReady)
        Build(false);
    do
    {
        Real r1 = Random::Next( );
        ir = (int)(r1 * xi);
        Real sxi = sx[ir];

        ak = sxi + (sx[ir + 1] - sxi) * Random::Next( );
        y = sfx[ir] * Random::Next();
    }
    while (y >= sfx[ir + 1] && y >= Density(ak));

    return ak;
}

///////////////////////////////////////////////////////////////////////  
//  SymGen::Next definition
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A7460 XB1.2.1 0x826BF808 PC1.2 0x009493C0 PC1.1 0x009546D0 PC1.0 0x009544C0 XB1.0 ?.
Real SymGen::Next()
{
    Real s,ak,y;
    int ir;

    if (NotReady)
        Build(true);
    do
    {
        s = 1.0;
        Real r1 = Random::Next();
        if (r1 > 0.5)
        {
            s = -1.0f;
            r1 = 1.0f - r1;
        }
        ir = (int)(r1 * xi);
        Real sxi = sx[ir];
        ak = sxi + (sx[ir + 1] - sxi) * Random::Next();
        y = sfx[ir] * Random::Next();
    }
    while (y >= sfx[ir + 1] && y >= Density(ak));

    return s * ak;
}

///////////////////////////////////////////////////////////////////////  
//  Normal::Normal definition
// Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A7560 XB1.2.1 0x826BF918 PC1.2 0x009494C0 PC1.1 0x00954790 PC1.0 0x00954580 XB1.0 ?.
Normal::Normal()
{
   //lint -save -e423
   if (count)
   {
       NotReady = false;
       xi = Nxi;
       sx = Nsx;
       sfx = Nsfx;
   }
   else
   {
       Build(true);
       Nxi = xi;
       Nsx = sx;
       Nsfx = sfx;
   }
   count++;
   //lint -restore
}

///////////////////////////////////////////////////////////////////////  
//  Normal::~Normal definition
//
// Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A6E00 XB1.2.1 0x826BF028 PC1.2 0x00948D60 PC1.1 0x009540F0 PC1.0 0x00953EE0 XB1.0 ?.
Normal::~Normal()
{
   count--;
   if (count)
       NotReady = true;
}

///////////////////////////////////////////////////////////////////////  
//  Normal::Density definition
//

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (restructured).
// FUNCTION PC1.2.1 0x007A6E90 XB1.2.1 0x826BF0E0 PC1.2 0x00948DF0 PC1.1 0x00954170 PC1.0 0x00953F60 XB1.0 ?.
Real Normal::Density(Real x) const
{
    return (fabs(x) > 8.0f) ? 0.0f :
        0.398942280f * float(exp(float(-x * x * 0.5f)));
}

///////////////////////////////////////////////////////////////////////  
//  ln_gamma definition
//

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
Real ln_gamma(Real xx)
{
   // log gamma function adapted from numerical recipes in C

   if (xx < 1.0)                           // Use reflection formula
   {
      float piz = 3.14159265359f * (1.0f - xx);
      return float(log(piz / float(sin(float(piz)))) - ln_gamma(2.0f - xx));
   }
   else
   {
        static double cof[6] = 
        {
            76.18009173,
            -86.50532033,
            24.01409822,
            -1.231739516,
            0.120858003e-2,
            -0.536382e-5
        };

        double x = xx-1.0;
        double tmp = x + 5.5;

        tmp -= (x + 0.5) * log(tmp);
        double ser=1.0;

        for (int j = 0; j <= 5; j++)
        {
            x += 1.0; ser += cof[j] / x;
        }

        return float(-tmp + log(2.50662827465f * ser));
   }
}

// Identification routines for each class - may not work on all compilers?

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A6EF0 XB1.2.1 0x826BF150 PC1.2 0x00948E50 PC1.1 0x009541C0 PC1.0 0x00953FB0 XB1.0 ?.
char* Random::Name()            { return "Random"; }

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 F0x0078E970 XB1.2.1 ? PC1.2 F0x00930730 PC1.1 F0x0093F040 PC1.0 F0x0093EF00 XB1.0 ?.
// FUNCTION PC1.2.1 0x007A6F00 XB1.2.1 0x826BF160 PC1.2 0x00948E60 PC1.1 0x009541D0 PC1.0 0x00953FC0 XB1.0 ?.
char* Uniform::Name()           { return "Uniform"; }

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A6F10 XB1.2.1 0x826BF170 PC1.2 0x00948E70 PC1.1 0x009541E0 PC1.0 0x00953FD0 XB1.0 ?.
char* Normal::Name()            { return "Normal"; }

// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A6F20 XB1.2.1 0x826BF180 PC1.2 0x00948E80 PC1.1 0x009541F0 PC1.0 0x00953FE0 XB1.0 ?.
char* PosGen::Name()            { return "PosGen"; }

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
char* SymGen::Name()            { return "SymGen"; }

// FUNCTION PC1.2.1 0x0078E970 XB1.2.1 0x826A4918 PC1.2 0x00930730 PC1.1 0x0093F040 PC1.0 0x0093EF00 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078E990 XB1.2.1 0x826A4960 PC1.2 0x00930750 PC1.1 0x0093F070 PC1.0 0x0093EF30 XB1.0 ?.

// FUNCTION PC1.2.1 0x007A6F30 XB1.2.1 0x826BF190 PC1.2 0x00948E90 PC1.1 0x00954200 PC1.0 0x00953FF0 XB1.0 ?.

// FUNCTION PC1.2.1 0x007A6F70 XB1.2.1 0x826BF210 PC1.2 0x00948ED0 PC1.1 0x00954220 PC1.0 0x00954010 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A7090 XB1.2.1 0x826BF378 PC1.2 0x00948FF0 PC1.1 0x00954300 PC1.0 0x009540F0 XB1.0 ?.

// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x007A7100 XB1.2.1 0x826BF400 PC1.2 0x00949060 PC1.1 0x00954370 PC1.0 0x00954160 XB1.0 ?.
