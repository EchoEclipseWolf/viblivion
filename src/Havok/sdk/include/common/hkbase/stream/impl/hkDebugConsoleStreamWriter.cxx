// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/stream/impl/hkDebugConsoleStreamWriter.cxx).
/* Havok 3.1 hkDebugConsoleStreamWriter (hkbase/stream/impl). */
#ifndef HK_BASE_HKDEBUGCONSOLESTREAMWRITER_CXX
#define HK_BASE_HKDEBUGCONSOLESTREAMWRITER_CXX
#include <hkbase/stream/hkStreambufFactory.h>
#include <hkbase/stream/hkStreamWriter.h>
#include <stdio.h>
#include <windows.h>

// Name src: TDU PDB.
// Type location src: OR PDB.
class hkDebugConsoleStreamWriter : public hkStreamWriter
{
public:
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	HK_FORCE_INLINE hkDebugConsoleStreamWriter(hkStreambufFactory::StdStream) {}
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 0x008BB8F0 XB1.2.1 0x827CC058 PC1.2 0x00713C90 PC1.1 0x0078CF20 PC1.0 0x0078D180 XB1.0 ?.
	// Unterminated buffers are copied into a terminated temporary first.
	virtual int write(const void* buf, int nbytes)
	{
		if (nbytes)
		{
			const char* s = static_cast<const char*>(buf);
			if (s[nbytes - 1] == 0)
			{
				OutputDebugStringA(s);
				printf("%s", s);
			}
			else
			{
				hkArray<char> tmp(nbytes + 1);
				for (int i = 0; i < nbytes; i++)
				{
					tmp[i] = s[i];
				}
				tmp[nbytes] = 0;
				OutputDebugStringA(tmp.begin());
				printf("%s", tmp.begin());
			}
		}
		return nbytes;
	}
	// Name src: OR PDB.
	// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
	virtual hkBool isOk() const { return true; }
};

#endif
