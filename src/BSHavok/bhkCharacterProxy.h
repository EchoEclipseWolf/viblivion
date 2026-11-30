// File src: OR PDB (W:/Altar/Oblivion/Sources/BSHavok/bhkCharacterProxy.h).
#ifndef BSHAVOK_BHKCHARACTERPROXY_H
#define BSHAVOK_BHKCHARACTERPROXY_H

#include "BSHavok/bhkCharacterPointCollector.h"
#include "BSHavok/bhkSerializable.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiRTTI.h"
#include <hkdynamics/world/hkWorld.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxy.h>
#include <hkutilities/charactercontrol/characterproxy/hkCharacterProxyCinfo.h>
#include "Types.h"
class NiPoint3;

// CLASS ahkCharacterProxy. Name src: EXE
// Havok cinfo of a character proxy (0x70 bytes); adds nothing to the SDK cinfo.
// Type location src: FNV PDB.
// CLASS bhkCharacterProxyCinfo. Name src: OR PDB
struct bhkCharacterProxyCinfo : public hkSerializableCinfo, public hkCharacterProxyCinfo  // Name src: OR PDB
{
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkCharacterProxyCinfo() BHK_CINFO_NOTHROW {}
};

// Type location src: OR PDB.
class ahkCharacterProxy : public hkCharacterProxy
{
public:
    // operator new / delete. Name src: OR PDB
    HK_DECLARE_CLASS_ALLOCATOR(HK_MEMORY_CLASS_CHARACTER)
    // FUNCTION PC1.2.1 0x008B9CA0 XB1.2.1 0x827C9588 PC1.2 0x00712030 PC1.1 0x0076F020 PC1.0 0x0076F370 XB1.0 ?.
    ahkCharacterProxy(const bhkCharacterProxyCinfo& arInfo);
    // Removes the entity and phantom listeners and empties both lists.
    // Name & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9D60 XB1.2.1 0x827C96D0 PC1.2 0x007120F0 PC1.1 0x0076F0F0 PC1.0 0x0076F440 XB1.0 ?.
    void RemoveEntityListeners();

protected:
    void* m_userData;                   // B0 Name src: OR PDB
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void* getUserData() { return m_userData; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void setUserData(void* aUserData) { m_userData = aUserData; }
};

// Type location src: OR PDB.
// CLASS bhkCharacterProxy. Name src: EXE
class bhkCharacterProxy : public bhkSerializable
{
public:
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 0x0060D900 XB1.2.1 0x8239EC40 PC1.2 0x0060D740 PC1.1 0x005FD4C0 PC1.0 0x005FD590 XB1.0 ?.
    NiDeclareRTTI;
    // FUNCTION PC1.2.1 0x00890240 XB1.2.1 0x82798CC0 PC1.2 0x006E8640 PC1.1 0x00718FE0 PC1.0 0x0071A280 XB1.0 ?.
    bhkCharacterProxy();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void MarkRead();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void UnMarkRead();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void CheckSupport(const hkVector4& arDirection, hkSurfaceInfo& arInfo);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008902A0 XB1.2.1 0x82798D20 PC1.2 0x006E86A0 PC1.1 0x00719040 PC1.0 0x0071A2E0 XB1.0 ?.
    virtual UInt32 QCinfoSize();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9AE0 XB1.2.1 0x827C98E8 PC1.2 0x00711E60 PC1.1 0x0076EE50 PC1.0 0x0076F190 XB1.0 ?.
    virtual void LoadBinary(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9B20 XB1.2.1 0x827C9958 PC1.2 0x00711EA0 PC1.1 0x0076EE90 PC1.0 0x0076F1D0 XB1.0 ?.
    virtual void LinkObject(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9B60 XB1.2.1 0x827C99C0 PC1.2 0x00711EE0 PC1.1 0x0076EED0 PC1.0 0x0076F210 XB1.0 ?.
    virtual bool RegisterStreamables(NiStream& arStream);
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9BA0 XB1.2.1 0x827C9A48 PC1.2 0x00711F20 PC1.1 0x0076EF10 PC1.0 0x0076F250 XB1.0 ?.
    virtual void SaveBinary(NiStream& arStream);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9C80 XB1.2.1 0x827C9C40 PC1.2 0x00712010 PC1.1 0x0076F000 PC1.0 0x0076F340 XB1.0 ?.
    virtual hkWorld* GethkWorld();
    // Name src: Gamebryo 1.2.2.6. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9A20 XB1.2.1 0x827C9790 PC1.2 0x00711DA0 PC1.1 0x0076EDA0 PC1.0 0x0076F0E0 XB1.0 ?.
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9F00 XB1.2.1 0x827C9CA8 PC1.2 0x00712290 PC1.1 0x0076F290 PC1.0 0x0076F5E0 XB1.0 ?.
    virtual hkSerializableCinfo* CreateCinfo(bool& arCreated);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bhkCharacterProxyCinfo* QCinfoPtr() { bool bCreated; return (bhkCharacterProxyCinfo*)CreateCinfo(bCreated); }

protected:
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9BE0 XB1.2.1 0x827C9BC8 PC1.2 0x00711F70 PC1.1 0x0076EF60 PC1.0 0x0076F2A0 XB1.0 ?.
    virtual void Link(bool abAttach);
public:
    // Name src: EXE. Args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9F80 XB1.2.1 0x827C9E60 PC1.2 0x00712310 PC1.1 0x0076F310 PC1.0 0x0076F660 XB1.0 ?.
    virtual void GetViewerStrings(NiViewerStringsArray* apStrings);

protected:
    // Integrates the proxy for a physics step with a fresh collector and the stored one.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x008902B0 XB1.2.1 0x82798D28 PC1.2 0x006E86B0 PC1.1 0x00719050 PC1.0 0x0071A2F0 XB1.0 ?.
    void Integrate(hkStepInfo& arStep);
public:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void SetPosition(const hkVector4& arPos);
    // Name src: OR PDB
    void SetPosition(const NiPoint3&);

    // Detaches the proxy listeners and resets the collector.
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9F60 XB1.2.1 0x827C9D38 PC1.2 0x007122F0 PC1.1 0x0076F2F0 PC1.0 0x0076F640 XB1.0 ?.
    void CleanUp();

    // Sets the proxy velocity through its virtual slot.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x005639A0 XB1.2.1 ? PC1.2 0x00563930 PC1.1 - PC1.0 - XB1.0 ?.
    void SetLinearVelocity(const hkVector4& arVelocity);
    // Name src: OR PDB
    void SetLinearVelocity(const NiPoint3&);
    // Reads the proxy velocity into a Ni vector.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 0x005639D0 XB1.2.1 ? PC1.2 0x00563960 PC1.1 0x00557400 PC1.0 0x00557CD0 XB1.0 ?.
    void GetLinearVelocity(NiPoint3& apOut);
    // Fills a cinfo from the wrapped proxy.
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9A00 XB1.2.1 ? PC1.2 0x00711D80 PC1.1 0x0076ED80 PC1.0 0x0076F0C0 XB1.0 ?.
    void GetCinfo(bhkCharacterProxyCinfo& arInfo);
    // Builds the Havok proxy from a cinfo and installs it.
    // Name & args & locals src: OR PDB.
    // FUNCTION PC1.2.1 0x008B9E50 XB1.2.1 0x827C9828 PC1.2 0x007121E0 PC1.1 0x0076F1F0 PC1.0 0x0076F540 XB1.0 ?.
    virtual void Init(hkSerializableCinfo* arInfo);
    // FUNCTION PC1.2.1 0x008B9DD0 XB1.2.1 0x827C9DF0 PC1.2 0x00712160 PC1.1 0x0076F170 PC1.0 0x0076F4C0 XB1.0 ?.
    virtual ~bhkCharacterProxy();

    // GLOBAL PC1.2.1 0x00BA8020 XB1.2.1 ? PC1.2 0x00B9CA20 PC1.1 0x00B63A5C PC1.0 0x00B49DE4 XB1.0 ?. Name src: OR PDB
    static UInt32 iCount;

    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddCharacterProxyListener(hkCharacterProxyListener* apListener);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RemoveCharacterProxyListener(hkCharacterProxyListener* apListener);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    class bhkShapePhantom* GetShapePhantom();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkCharacterProxy* operator*() { return this ? static_cast<hkCharacterProxy*>(phkObject) : 0; }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkVector4& GethkPosition()
    {
        hkCharacterProxy* pp = **this;
        return pp ? pp->getPosition() : hkVector4Zero;
    }
    // Position in Gamebryo units.
    // Name src: OR PDB. Args src: FNV PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void GetPosition(NiPoint3& arPos);
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    const hkVector4& GethkLinearVelocity()
    {
        hkCharacterProxy* pp = **this;
        return pp ? pp->getLinearVelocity() : hkVector4Zero;
    }
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    hkShapePhantom* GethkShapePhantom()
    {
        hkCharacterProxy* pp = **this;
        return pp ? pp->getShapePhantom() : 0;
    }

protected:
    bhkCharacterPointCollector m_ignoredCollisionStartCollector; // 0x10. Name src: OR PDB
public:
    // Name src: Gamebryo 1.2.2.6. Args src: OR PDB.
    // FUNCTION PC1.2.1 F0x006EC2E0 XB1.2.1 ? PC1.2 0x00711F60 PC1.1 0x0076EF50 PC1.0 0x0076F290 XB1.0 ?.
    virtual bool IsEqual(NiObject* apObject);
    // Name & args src: OR PDB.
    // FUNCTION PC1.2.1 F0x008B6950 XB1.2.1 ? PC1.2 F0x00707970 PC1.1 F0x00757FB0 PC1.0 F0x0079AC60 XB1.0 ?.
    virtual void KillCinfo(bool abCreated);
protected:
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void AddbhkRefs();
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    void RembhkRefs();
};

// Name src: OR PDB.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void bhkCharacterProxy::MarkRead()
{
    GethkWorld()->markForRead();
}

#endif
