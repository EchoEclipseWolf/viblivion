// File src: OR PDB (W:/Altar/Oblivion/Sources/SpeedTree/LibRandom_Source/RobertDavies_Random.h).
//         Name: RobertDavies_Random.h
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

#pragma once
#include "ExtendedReal.h"

//typedef Real (*PDF)(Real);                // probability density function
//Real ln_gamma(Real);                      // log gamma function

// forward references

class RepeatedRandom;
class SelectedRandom;

///////////////////////////////////////////////////////////////////////  
//  class Random declaration
//

// Type location src: OR PDB.
// CLASS Random. Name src: SpeedTreeRT 1.6.0
class Random
{
public:

        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Random() { }                            // do nothing
virtual ~Random() { }                           // make destructors virtual

// Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  void            Set(double s);          // set seed (0 < seed < 1)
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  double          Get( );                 // get seed
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A6D30 XB1.2.1 ? PC1.2 0x00948C90 PC1.1 0x00954030 PC1.0 0x00953E20 XB1.0 ?.
static  void            SetLong(long s);        // set seed (0 < seed < 1)
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
static  long            GetSeed( );             // get seed
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A6FD0 XB1.2.1 0x826BF260 PC1.2 0x00948F30 PC1.1 0x00954240 PC1.0 0x00954030 XB1.0 ?.
virtual Real            Next( );                // get new value
// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A6EF0 XB1.2.1 0x826BF150 PC1.2 0x00948E50 PC1.1 0x009541C0 PC1.0 0x00953FB0 XB1.0 ?.
virtual char*           Name( );                // identification
// Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 F0x0060D0B0 XB1.2.1 ? PC1.2 F0x006F0930 PC1.1 F0x005FCA30 PC1.0 F0x00759980 XB1.0 ?.
virtual Real            Density(Real) const;    // used by PosGen & Asymgen
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078E9A0 XB1.2.1 0x826A48F8 PC1.2 0x009306F0 PC1.1 0x0093F020 PC1.0 0x0093EEC0 XB1.0 ?.
virtual ExtReal         Mean( ) const       { return 0.5f; }            // mean of distribution
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 0x0078E950 XB1.2.1 0x826A4968 PC1.2 0x00930710 PC1.1 0x0093F080 PC1.0 0x0093EEE0 XB1.0 ?.
virtual ExtReal         Variance( ) const   { return 1.0f / 12.0f; }    // variance of distribution
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 F0x0091FEA0 XB1.2.1 ? PC1.2 F0x0060E1E0 PC1.1 F0x00818790 PC1.0 F0x0063A1D0 XB1.0 ?.
virtual int             nelems( ) const     { return 1; }
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 F0x0060D0A0 XB1.2.1 ? PC1.2 F0x009569D0 PC1.1 F0x005287E0 PC1.0 F0x00463110 XB1.0 ?.
virtual void            tDelete( ) { }          // delete components of sum
// Name src: SpeedTreeRT 1.6.0.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
virtual void            load(int*, Real*, Random**);

private:
static  double          seed;                   // seed
static  Real            Buffer[128];            // for mixing random numbers
// Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
// FUNCTION PC1.2.1 0x007A6CD0 XB1.2.1 0x826BEEC8 PC1.2 0x00948C30 PC1.1 0x00953FE0 PC1.0 0x00953DD0 XB1.0 ?.
static  Real            Raw( );                 // unmixed random numbers
//        void            operator=(const Random&) { }                    // private so can't access
};

///////////////////////////////////////////////////////////////////////  
//  class Uniform declaration
//

// Type location src: OR PDB.
// CLASS Uniform. Name src: SpeedTreeRT 1.6.0
class Uniform : public Random
{
    public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Uniform( ) { }

        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 F0x0078E970 XB1.2.1 ? PC1.2 F0x00930730 PC1.1 F0x0093F040 PC1.0 F0x0093EF00 XB1.0 ?.
        char*           Name( );                
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        Real            Next( )                 { return Random::Next(); }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ExtReal         Mean( ) const           { return 0.5f; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ExtReal         Variance( ) const       { return 1.0f / 12.0f; }
        // Name src: SpeedTreeRT 1.6.0. Args src: OR PDB.
        // FUNCTION PC1.2.1 0x0078E9C0 XB1.2.1 0x826A4980 PC1.2 0x00930760 PC1.1 0x0093F0A0 PC1.0 0x0093EF40 XB1.0 ?.
        Real            Density(Real x) const   { return (x < 0.0f || x > 1.0f) ? 0.0f : 1.0f; }

//        void            operator=(const Uniform&) { }               // private so can't access
};

///////////////////////////////////////////////////////////////////////  
//  class PosGen declaration
//

// Type location src: OR PDB.
// CLASS PosGen. Name src: SpeedTreeRT 1.6.0
class PosGen : public Random
{
    public:
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        PosGen( );                          // constructor
        // Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A6DD0 XB1.2.1 ? PC1.2 0x00948D30 PC1.1 0x009540C0 PC1.0 0x00953EB0 XB1.0 ?.
        ~PosGen( );                         // destructor

        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A6F20 XB1.2.1 0x826BF180 PC1.2 0x00948E80 PC1.1 0x009541F0 PC1.0 0x00953FE0 XB1.0 ?.
        char*           Name( );            // identification
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A73A0 XB1.2.1 0x826BF720 PC1.2 0x00949300 PC1.1 0x00954640 PC1.0 0x00954430 XB1.0 ?.
        Real            Next( );            // to get a single new value
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 0x007A6DB0 XB1.2.1 0x826BF010 PC1.2 0x00948D10 PC1.1 0x009540A0 PC1.0 0x00953E90 XB1.0 ?.
        ExtReal         Mean( ) const           { return (ExtReal)Missing; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        ExtReal         Variance( ) const       { return (ExtReal)Missing; }

//        void            operator=(const PosGen&){ }                 // private so can't access

    protected:
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A71D0 XB1.2.1 0x826BF518 PC1.2 0x00949130 PC1.1 0x00954490 PC1.0 0x00954280 XB1.0 ?.
        void            Build(bool);        // called on first call to Next
        Real            xi, *sx, *sfx;  // Name src: SpeedTreeRT 1.6.0
        bool            NotReady;  // Name src: SpeedTreeRT 1.6.0
};

///////////////////////////////////////////////////////////////////////  
//  class SymGen declaration
//

// Type location src: OR PDB.
// CLASS SymGen. Name src: SpeedTreeRT 1.6.0
class SymGen : public PosGen
{
    public:
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
        char*           Name( );            // identification
        // Name & args & locals src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A7460 XB1.2.1 0x826BF808 PC1.2 0x009493C0 PC1.1 0x009546D0 PC1.0 0x009544C0 XB1.0 ?.
        Real            Next( );            // to get a single new value

//        void            operator=(const SymGen&) { }                // private so can't access
};

///////////////////////////////////////////////////////////////////////  
//  class Normal declaration
//

// Type location src: OR PDB.
// CLASS Normal. Name src: SpeedTreeRT 1.6.0
class Normal : public SymGen
{
    public:
        // Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A7560 XB1.2.1 0x826BF918 PC1.2 0x009494C0 PC1.1 0x00954790 PC1.0 0x00954580 XB1.0 ?.
        Normal( );
        // Args src: SpeedTreeRT. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A6E00 XB1.2.1 0x826BF028 PC1.2 0x00948D60 PC1.1 0x009540F0 PC1.0 0x00953EE0 XB1.0 ?.
        ~Normal( );

        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (verbatim).
        // FUNCTION PC1.2.1 0x007A6F10 XB1.2.1 0x826BF170 PC1.2 0x00948E70 PC1.1 0x009541E0 PC1.0 0x00953FD0 XB1.0 ?.
        char*           Name( );                // identification
        // Name & args src: SpeedTreeRT 1.6.0. Body src: SpeedTreeRT (restructured).
        // FUNCTION PC1.2.1 0x007A6E90 XB1.2.1 0x826BF0E0 PC1.2 0x00948DF0 PC1.1 0x00954170 PC1.0 0x00953F60 XB1.0 ?.
        Real            Density(Real) const;    // normal density function
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 0x007A6E50 XB1.2.1 0x826BF0B0 PC1.2 0x00948DB0 PC1.1 0x00954130 PC1.0 0x00953F20 XB1.0 ?.
        ExtReal         Mean() const            { return 0.0f; }
        // Name src: SpeedTreeRT 1.6.0.
        // FUNCTION PC1.2.1 0x007A6E70 XB1.2.1 0x826BF0C8 PC1.2 0x00948DD0 PC1.1 0x00954150 PC1.0 0x00953F40 XB1.0 ?.
        ExtReal         Variance() const        { return 1.0f; }

private:
//        void            operator=(const Normal&) { }                // private so can't access
static  Real            Nxi, *Nsx, *Nsfx;       // so we need initialise only once
static  long            count;                  // assume initialised to 0

};
