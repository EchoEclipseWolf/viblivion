// File src: OR PDB (W:/Altar/Oblivion/Sources/Havok/sdk/include/common/hkbase/htl/hkAlgorithm.inl).
#ifndef HK_BASE_HKALGORITHM_INL
#define HK_BASE_HKALGORITHM_INL


namespace hkAlgorithm
{
    // Name src: OR PDB.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    template <typename T, typename L>
    void HK_CALL quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        HK_ALIGN16( T str );

    begin:
        i = h;
        j = d;

        str = pArr[(d + h) >> 1];

        do
        {
            while (cmpLess(pArr[j], str)) { j++; }
            while (cmpLess(str, pArr[i])) { i--; }

            if (i >= j)
            {
                if (i != j)
                {
                    HK_ALIGN16( T zal );
                    zal = pArr[i];
                    pArr[i] = pArr[j];
                    pArr[j] = zal;
                }

                i--;
                j++;
            }
        }
        while (j <= i);

        if (d < i)
        {
            quickSortRecursive(pArr, d, i, cmpLess);
        }

        if (j < h)
        {
            d = j;
            goto begin;
        }
    }
}

#endif
