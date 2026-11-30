// File src: TDU PDB (/Eden-prog/Games/TestDrive/Dev/Libs/Xenon/MiddleWare/Havok3.1.1/obj/xenon-net_7-1/havok_2_client/release/hkutilities/hkWorldViewerBase.obj).

#include <hkbase/string/hkString.h>
#include <hkutilities/visualdebugger/viewer/hkWorldViewerBase.h>

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x00949180 XB1.2.1 0x82875A10 PC1.2 0x007A1520 PC1.1 0x0083C1C0 PC1.0 0x0083C0B0 XB1.0 ?.
hkWorldViewerBase::~hkWorldViewerBase()
{
    if (m_context)
    {
        m_context->removeWorldAddedListener(this);
        m_context->removeReference();
        m_context = HK_NULL;
    }
}

// Name src: OR PDB.
// FUNCTION PC1.2.1 0x009491F0 XB1.2.1 0x82875AD0 PC1.2 0x007A1590 PC1.1 0x0083C230 PC1.0 0x0083C120 XB1.0 ?.
hkWorldViewerBase::hkWorldViewerBase(const hkArray<hkProcessContext*>& contexts)
    : hkProcess(true)
{
    m_context = HK_NULL;
    for (int i = 0, n = contexts.getSize(); i < n; i++)
    {
        if (hkString::strCmp("Physics", contexts[i]->getType()) == 0)
        {
            m_context = static_cast<hkPhysicsContext*>(contexts[i]);
            break;
        }
    }
    if (m_context)
    {
        m_context->addWorldAddedListener(this);
        m_context->addReference();
    }
}
// FUNCTION PC1.2.1 0x009492A0 XB1.2.1 0x82875BF0 PC1.2 0x007A1640 PC1.1 0x0083C2E0 PC1.0 0x0083C1D0 XB1.0 ?.
// FUNCTION PC1.2.1 0x009491E0 XB1.2.1 0x82875AC8 PC1.2 0x007A1580 PC1.1 0x0083C220 PC1.0 0x0083C110 XB1.0 ?.
