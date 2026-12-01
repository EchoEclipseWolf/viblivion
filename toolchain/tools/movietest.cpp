// Offline MovieDecoder check: decodes every frame, writes a few BMPs, prints timings; fails on GPL/nonfree FFmpeg.
//   movietest <out dir> <movie.bik>...
#include "Port/MovieDecoder.h"
extern "C"
{
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libswscale/swscale.h>
}
#include <chrono>
#include <stdio.h>
#include <string.h>
#include <string>
#include <thread>
#include <vector>

namespace
{
    // Takes everything at once, as if played instantly.
    class NullSink : public MovieAudioSink
    {
    public:
        uint64_t uiFrames = 0;
        uint32_t Write(const int16_t*, uint32_t auiFrames) override { uiFrames += auiFrames; return auiFrames; }
        uint64_t Played() override { return uiFrames; }
        void Play(bool) override {}
    };

    NullSink* s_pLastSink;

    MovieAudioSink* CreateSink(void*, uint32_t, uint32_t)
    {
        return s_pLastSink = new NullSink;
    }

    void Put32(uint8_t* apDst, uint32_t auiValue)
    {
        for (int i = 0; i < 4; i++)
            apDst[i] = (uint8_t)(auiValue >> (8 * i));
    }

    // 32-bit top-down BMP; the minimal FFmpeg has no image encoders.
    bool WriteBmp(const char* apPath, const uint8_t* apBgra, uint32_t auiPitch, int aiW, int aiH)
    {
        uint32_t uiRow = (uint32_t)aiW * 4;
        uint8_t aHeader[54] = {'B', 'M'};
        Put32(aHeader + 2, 54 + uiRow * aiH);
        Put32(aHeader + 10, 54);
        Put32(aHeader + 14, 40);
        Put32(aHeader + 18, (uint32_t)aiW);
        Put32(aHeader + 22, (uint32_t)-aiH);
        aHeader[26] = 1;
        aHeader[28] = 32;
        FILE* f = fopen(apPath, "wb");
        if (!f)
            return false;
        bool bOk = fwrite(aHeader, 1, sizeof(aHeader), f) == sizeof(aHeader);
        for (int y = 0; y < aiH && bOk; y++)
            bOk = fwrite(apBgra + (size_t)y * auiPitch, 1, uiRow, f) == uiRow;
        return fclose(f) == 0 && bOk;
    }
}

int main(int argc, char** argv)
{
    if (argc < 3)
    {
        fprintf(stderr, "usage: movietest <out dir> <movie.bik>...\n");
        return 2;
    }
    // the equivalent of ffmpeg -L for the DLLs we load
    const char* apLicence[] = {avutil_license(), avcodec_license(), avformat_license(), swscale_license()};
    const char* pConfig = avcodec_configuration();
    bool bGpl = strstr(pConfig, "--enable-gpl") || strstr(pConfig, "--enable-nonfree");
    for (int i = 0; i < 4; i++)
        bGpl |= strncmp(apLicence[i], "LGPL", 4) != 0;
    printf("FFmpeg %s; licence avutil %s, avcodec %s, avformat %s, swscale %s: %s\n", av_version_info(), apLicence[0],
        apLicence[1], apLicence[2], apLicence[3], bGpl ? "NOT LGPL-ONLY" : "LGPL only");
    if (bGpl)
        return 1;
    int iFailed = 0;
    for (int a = 2; a < argc; a++)
    {
        std::string kPath = argv[a];
        size_t uiSlash = kPath.find_last_of("\\/");
        std::string kName = uiSlash == std::string::npos ? kPath : kPath.substr(uiSlash + 1);
        s_pLastSink = nullptr;
        auto t0 = std::chrono::steady_clock::now();
        MovieDecoder* pDec = MovieDecoder::Open(kPath.c_str(), CreateSink, nullptr);
        if (!pDec)
        {
            printf("%-28s open failed\n", kName.c_str());
            iFailed++;
            continue;
        }
        NullSink* pSink = s_pLastSink;
        uint32_t uiFrames = pDec->Frames();
        uint32_t uiShots[2] = {uiFrames / 4, uiFrames / 2};
        uint32_t uiGot = 0;
        while (uiGot < uiFrames)
        {
            while (!pDec->FrameReady())
                std::this_thread::yield();
            if (!pDec->Advance())
                break;
            for (int s = 0; s < 2; s++)
            {
                uint32_t uiPitch;
                const uint8_t* pPixels = pDec->Pixels(&uiPitch);
                if (uiGot == uiShots[s] && pPixels)
                {
                    std::string kOut = std::string(argv[1]) + "/" + kName.substr(0, kName.size() - 4) + "_" + std::to_string(uiGot) + ".bmp";
                    for (size_t i = 0; i < kOut.size(); i++)
                        if (kOut[i] == ' ')
                            kOut[i] = '_';
                    if (!WriteBmp(kOut.c_str(), pPixels, uiPitch, (int)pDec->Width(), (int)pDec->Height()))
                        printf("  bmp write failed: %s\n", kOut.c_str());
                }
            }
            uiGot++;
        }
        double fSec = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        MovieStats k = pDec->Stats();
        double fLen = (double)uiFrames * pDec->RateDen() / pDec->RateNum();
        printf("%-28s %4ux%-4u %6.3f fps %5u frames (%5.1f s) got %5u shown %5u dropped %u; %6.2f s decode, %5.2f ms/frame; "
               "audio %u Hz x%u, %llu samples (%5.1f s)\n",
            kName.c_str(), pDec->Width(), pDec->Height(), (double)pDec->RateNum() / pDec->RateDen(), uiFrames, fLen, uiGot,
            k.uiShown, k.uiDropped, fSec, fSec * 1000.0 / (uiGot ? uiGot : 1), pDec->AudioRate(), pDec->AudioChannels(),
            (unsigned long long)k.uiAudioFrames, pDec->AudioRate() ? (double)k.uiAudioFrames / pDec->AudioRate() : 0.0);
        if (uiGot != uiFrames)
            iFailed++;
        (void)pSink;
        delete pDec;
    }
    return iFailed ? 1 : 0;
}
