// File src: OR PDB (W:/Altar/Oblivion/Sources/TES Shared/Sky/Precipitation.h).
#ifndef TESSHARED_PRECIPITATION_H
#define TESSHARED_PRECIPITATION_H

#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
#include "Types.h"

// Type location src: OR PDB.
// CLASS Precipitation. Name src: EXE
class Precipitation
{
    friend class Sky;
    // FUNCTION PC1.2.1 0x0053D520 XB1.2.1 ? PC1.2 0x0053D590 PC1.1 0x00531FA0 PC1.0 0x00532550 XB1.0 ?.
    Precipitation();
    // FUNCTION PC1.2.1 0x0053D5D0 XB1.2.1 0x82291A20 PC1.2 0x0053D640 PC1.1 0x00532040 PC1.0 0x005325F0 XB1.0 ?.
    virtual ~Precipitation();
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    float GetParticleBirthRate() const { return fBirthRate; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0053D6C0 XB1.2.1 0x822925F0 PC1.2 0x0053D730 PC1.1 0x00532140 PC1.0 0x005326F0 XB1.0 ?.
    void FlushAll();
private:
    // Attaches to the weather root node.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x0053D8F0 XB1.2.1 ? PC1.2 0x0053D960 PC1.1 0x00532120 PC1.0 0x005326D0 XB1.0 ?.
    void Initialize();
    // Builds the precipitation geometry from a model.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0053F1F0 XB1.2.1 0x82291B98 PC1.2 0x0053F260 PC1.1 0x00533A20 PC1.0 0x00534030 XB1.0 ?.
    void Load(const char* apFilename, const class TESWeather* weather = 0);
    // Builds the precipitation geometry of one particle system (0x53DA20, not recovered).
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0053DA20 XB1.2.1 0x822926B8 PC1.2 0x0053DA90 PC1.1 0x00532340 PC1.0 0x005328F0 XB1.0 ?.
    NiGeometry* CreateShaderGeometry(class NiParticleSystem* apSystem, const NiTransform& arWorld, bool abSnow);
    // Queues the model load, or builds the geometry right away.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x0053F420 XB1.2.1 0x82291AB0 PC1.2 0x0053F490 PC1.1 0x00533C40 PC1.0 0x00534250 XB1.0 ?.
    void Load(const class TESModel* apFilename);
    // Updates the precipitation density and models with the weather.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x0053F4C0 XB1.2.1 0x82291E08 PC1.2 0x0053F530 PC1.1 0x00533CB0 PC1.0 0x005342C0 XB1.0 ?.
    void Update(float afDelta);

protected:
    // Only the members used so far are declared.
    NiPointer<NiNode> spCurrentPrecipRoot;       // 04 Name src: inferred. Name src: OR PDB
    NiPointer<NiNode> spLastPrecipRoot;   // 08 Name src: inferred. Name src: OR PDB
    class NiNode* pParent;          // 0C Name src: inferred. Name src: OR PDB
    float fBirthRate;                    // 10. Name src: OR PDB
    const TESModel* pQueuedModel;                  // 14. Name src: OR PDB
#ifdef TES4_PTR64
    const char* currentEffect = nullptr;
    const char* lastEffect = nullptr;
#endif
};

#endif
