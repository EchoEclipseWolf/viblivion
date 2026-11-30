// File src: TDU PDB (d:/eden-prog/games/testdrive/dev/libs/xenon/middleware/binkxenon/bink.h).
#ifndef __BINKH__
#define __BINKH__

#ifndef __RADBASEH__
#include "radbase.h"
#endif

RADDEFSTART

typedef struct BINK PTR4* HBINK;

struct BINKIO;
typedef S32  (RADLINK PTR4* BINKIOOPEN)         (struct BINKIO PTR4* Bnkio, const char PTR4 *name, U32 flags);
typedef U32  (RADLINK PTR4* BINKIOREADHEADER)   (struct BINKIO PTR4* Bnkio, S32 Offset, void PTR4* Dest,U32 Size);
typedef U32  (RADLINK PTR4* BINKIOREADFRAME)    (struct BINKIO PTR4* Bnkio, U32 Framenum,S32 origofs,void PTR4* dest,U32 size);
typedef U32  (RADLINK PTR4* BINKIOGETBUFFERSIZE)(struct BINKIO PTR4* Bnkio, U32 Size);
typedef void (RADLINK PTR4* BINKIOSETINFO)      (struct BINKIO PTR4* Bnkio, void PTR4* Buf,U32 Size,U32 FileSize,U32 simulate);
typedef U32  (RADLINK PTR4* BINKIOIDLE)         (struct BINKIO PTR4* Bnkio);
typedef void (RADLINK PTR4* BINKIOCLOSE)        (struct BINKIO PTR4* Bnkio);
typedef S32  (RADLINK PTR4* BINKIOBGCONTROL)    (struct BINKIO PTR4* Bnkio, U32 Control);

typedef void (RADLINK PTR4* BINKCBSUSPEND)    (struct BINKIO PTR4* Bnkio);
typedef S32  (RADLINK PTR4* BINKCBTRYSUSPEND) (struct BINKIO PTR4* Bnkio);
typedef void (RADLINK PTR4* BINKCBRESUME)     (struct BINKIO PTR4* Bnkio);
typedef void (RADLINK PTR4* BINKCBIDLE)       (struct BINKIO PTR4* Bnkio);

// Type location src: inferred.
typedef struct BINKIO {
  BINKIOREADHEADER ReadHeader;  // Name src: FNV PDB
  BINKIOREADFRAME  ReadFrame;  // Name src: FNV PDB
  BINKIOGETBUFFERSIZE GetBufferSize;  // Name src: FNV PDB
  BINKIOSETINFO SetInfo;  // Name src: FNV PDB
  BINKIOIDLE Idle;  // Name src: FNV PDB
  BINKIOCLOSE Close;  // Name src: FNV PDB
  BINKIOBGCONTROL BGControl;  // Name src: FNV PDB
  HBINK bink;  // Name src: FNV PDB
  volatile U32 ReadError;  // Name src: FNV PDB
  volatile U32 DoingARead;  // Name src: FNV PDB
  volatile U32 BytesRead;  // Name src: FNV PDB
  volatile U32 Working;  // Name src: FNV PDB
  volatile U32 TotalTime;  // Name src: FNV PDB
  volatile U32 ForegroundTime;  // Name src: FNV PDB
  volatile U32 IdleTime;  // Name src: FNV PDB
  volatile U32 ThreadTime;  // Name src: FNV PDB
  volatile U32 BufSize;  // Name src: FNV PDB
  volatile U32 BufHighUsed;  // Name src: FNV PDB
  volatile U32 CurBufSize;  // Name src: FNV PDB
  volatile U32 CurBufUsed;  // Name src: FNV PDB
  volatile U32 Suspended;  // Name src: FNV PDB
  volatile U8 iodata[128+32];  // Name src: FNV PDB

  // filled in by the caller
  BINKCBSUSPEND suspend_callback;  // Name src: FNV PDB
  BINKCBTRYSUSPEND try_suspend_callback;  // Name src: FNV PDB
  BINKCBRESUME resume_callback;  // Name src: FNV PDB
  BINKCBIDLE idle_on_callback;  // Name src: FNV PDB
  volatile U32 callback_control[16];  // buffer for background IO callback. Name src: FNV PDB
} BINKIO;

struct BINKSND;
typedef S32  (RADLINK PTR4* BINKSNDOPEN)       (struct BINKSND PTR4* BnkSnd, U32 freq, S32 bits, S32 chans, U32 flags, HBINK bink);
typedef S32  (RADLINK PTR4* BINKSNDREADY)      (struct BINKSND PTR4* BnkSnd);
typedef S32  (RADLINK PTR4* BINKSNDLOCK)       (struct BINKSND PTR4* BnkSnd, U8 PTR4* PTR4* addr, U32 PTR4* len);
typedef S32  (RADLINK PTR4* BINKSNDUNLOCK)     (struct BINKSND PTR4* BnkSnd, U32 filled);
typedef void (RADLINK PTR4* BINKSNDVOLUME)     (struct BINKSND PTR4* BnkSnd, S32 volume);
typedef void (RADLINK PTR4* BINKSNDPAN)        (struct BINKSND PTR4* BnkSnd, S32 pan);
typedef void (RADLINK PTR4* BINKSNDMIXBINS)    (struct BINKSND PTR4* BnkSnd, U32 PTR4* mix_bins, U32 total);
typedef void (RADLINK PTR4* BINKSNDMIXBINVOLS) (struct BINKSND PTR4* BnkSnd, U32 PTR4* vol_mix_bins, S32 PTR4* volumes, U32 total );
typedef S32  (RADLINK PTR4* BINKSNDONOFF)      (struct BINKSND PTR4* BnkSnd, S32 status);
typedef S32  (RADLINK PTR4* BINKSNDPAUSE)      (struct BINKSND PTR4* BnkSnd, S32 status);
typedef void (RADLINK PTR4* BINKSNDCLOSE)      (struct BINKSND PTR4* BnkSnd);

typedef BINKSNDOPEN  (RADLINK PTR4* BINKSNDSYSOPEN) (UINTa param);

// Type location src: inferred.
typedef struct BINKSND {

  U8 PTR4* sndwritepos;       // current write position. Name src: FNV PDB

  U32 audiodecompsize;  // Name src: FNV PDB

  U32 sndbufsize;             // sound buffer size. Name src: FNV PDB
  U8 PTR4* sndbuf;            // sound buffer. Name src: FNV PDB
  U8 PTR4* sndend;            // end of the sound buffer. Name src: FNV PDB
  UINTa sndcomp;              // sound compression handle. Name src: FNV PDB

  U8 PTR4* sndreadpos;        // current read position (needs to be after the pad). Name src: FNV PDB

  U32 padding;  // Name src: inferred

  U32 orig_freq;  // Name src: FNV PDB
  U32 freq;  // Name src: FNV PDB
  S32 bits,chans;  // Name src: FNV PDB

  S32 BestSizeIn16;  // Name src: FNV PDB
  U32 BestSizeMask;  // Name src: FNV PDB
  S32 OnOff;  // Name src: FNV PDB
  U32 Latency;  // Name src: FNV PDB
  U32 VideoScale;  // Name src: FNV PDB

  U32 sndendframe;            // frame number that the sound ends on. Name src: FNV PDB

  U32 sndpad;                 // padded this much audio. Name src: FNV PDB
  S32 sndprime;               // amount of data to prime the playahead. Name src: FNV PDB
  S32 NoThreadService;  // Name src: FNV PDB
  U32 SoundDroppedOut;  // Name src: FNV PDB
  U32 sndconvert8;            // convert back to 8-bit sound at runtime. Name src: FNV PDB
  U8 snddata[256];  // Name src: FNV PDB

  BINKSNDREADY Ready;  // Name src: FNV PDB
  BINKSNDLOCK Lock;  // Name src: FNV PDB
  BINKSNDUNLOCK Unlock;  // Name src: FNV PDB
  BINKSNDVOLUME Volume;  // Name src: FNV PDB
  BINKSNDPAN Pan;  // Name src: FNV PDB
  BINKSNDPAUSE Pause;  // Name src: FNV PDB
  BINKSNDONOFF SetOnOff;  // Name src: FNV PDB
  BINKSNDCLOSE Close;  // Name src: FNV PDB
  BINKSNDMIXBINS MixBins;  // Name src: FNV PDB
  BINKSNDMIXBINVOLS MixBinVols;  // Name src: FNV PDB

} BINKSND;

// Type location src: inferred.
typedef struct BINKRECT {
  S32 Left,Top,Width,Height;  // Name src: OR PDB
} BINKRECT;

#define BINKMAXDIRTYRECTS 8

// Type location src: inferred.
typedef struct BUNDLEPOINTERS {
  void* typeptr;  // Name src: FNV PDB
  void* type16ptr;  // Name src: FNV PDB
  void* colorptr;  // Name src: FNV PDB
  void* bits2ptr;  // Name src: FNV PDB
  void* motionXptr;  // Name src: FNV PDB
  void* motionYptr;  // Name src: FNV PDB
  void* dctptr;  // Name src: FNV PDB
  void* mdctptr;  // Name src: FNV PDB
  void* patptr;  // Name src: FNV PDB
} BUNDLEPOINTERS;

// Type location src: inferred.
typedef struct BINKPLANE
{
  S32 Allocate;  // Name src: OR PDB
  void * Buffer;  // Name src: OR PDB
  U32 BufferPitch;  // Name src: OR PDB
} BINKPLANE;

// Type location src: inferred.
typedef struct BINKFRAMEPLANESET
{
  BINKPLANE YPlane;  // Name src: OR PDB
  BINKPLANE cRPlane;  // Name src: OR PDB
  BINKPLANE cBPlane;  // Name src: OR PDB
  BINKPLANE APlane;  // Name src: OR PDB
} BINKFRAMEPLANESET;

#define BINKMAXFRAMEBUFFERS 2

// Type location src: inferred.
typedef struct BINKFRAMEBUFFERS
{
  S32 TotalFrames;  // Name src: OR PDB
  U32 YABufferWidth;  // Name src: OR PDB
  U32 YABufferHeight;  // Name src: OR PDB
  U32 cRcBBufferWidth;  // Name src: OR PDB
  U32 cRcBBufferHeight;  // Name src: OR PDB

  U32 FrameNum;  // Name src: OR PDB
  BINKFRAMEPLANESET Frames[ BINKMAXFRAMEBUFFERS ];  // Name src: OR PDB
} BINKFRAMEBUFFERS;

// Type location src: inferred.
typedef struct BINK {
  U32 Width;             // Width (1 based, 640 for example). Name src: OR PDB
  U32 Height;            // Height (1 based, 480 for example). Name src: OR PDB
  U32 Frames;            // Number of frames (1 based, 100 = 100 frames). Name src: OR PDB
  U32 FrameNum;          // Frame to *be* displayed (1 based). Name src: OR PDB
  U32 LastFrameNum;      // Last frame decompressed or skipped (1 based). Name src: OR PDB

  U32 FrameRate;         // Frame Rate Numerator. Name src: OR PDB
  U32 FrameRateDiv;      // Frame Rate Divisor (frame rate=numerator/divisor). Name src: OR PDB

  U32 ReadError;         // Non-zero if a read error has ocurred. Name src: OR PDB
  U32 OpenFlags;         // flags used on open. Name src: OR PDB
  U32 BinkType;          // Bink flags. Name src: OR PDB

  U32 Size;              // size of file. Name src: FNV PDB
  U32 FrameSize;         // The current frame's size in bytes. Name src: OR PDB
  U32 SndSize;           // The current frame sound tracks' size in bytes. Name src: OR PDB

  U32 FrameChangePercent; // very rough percentage of the frame that changed. Name src: OR PDB

  BINKRECT FrameRects[BINKMAXDIRTYRECTS];// Dirty rects from BinkGetRects. Name src: OR PDB
  S32 NumRects;  // Name src: OR PDB

  BINKFRAMEBUFFERS * FrameBuffers; // Bink frame buffers that we decompress to. Name src: OR PDB

  void PTR4* MaskPlane;  // pointer to the mask plane (Ywidth/16*Yheight/16). Name src: FNV PDB
  U32 MaskPitch;         // Mask Pitch. Name src: FNV PDB
  U32 MaskLength;        // total length of the mask plane. Name src: FNV PDB
  void PTR4* AsyncMaskPlane;  // pointer to the mask plane for async data. Name src: FNV PDB
  void PTR4* InUseMaskPlane;  // pointer to the mask plane in use. Name src: FNV PDB
  void PTR4* LastMaskPlane;   // pointer to the last mask plane. Name src: FNV PDB

  U32 LargestFrameSize;  // Largest frame size. Name src: OR PDB
  U32 InternalFrames;    // how many frames were potentially compressed. Name src: FNV PDB

  S32 NumTracks;         // how many tracks. Name src: OR PDB

  U32 Highest1SecRate;   // Highest 1 sec data rate. Name src: OR PDB
  U32 Highest1SecFrame;  // Highest 1 sec data rate starting frame. Name src: FNV PDB

  S32 Paused;            // is the bink movie paused?. Name src: FNV PDB

  // everything below is for internal Bink use

  S32 async_in_progress[2];   // is an async decompression in progress. Name src: FNV PDB

  U32 soundon;                // sound turned on?. Name src: OR PDB
  U32 videoon;                // video turned on?. Name src: OR PDB

  void PTR4* compframe;       // compressed frame data. Name src: FNV PDB
  U32 compframesize;          // compressed frame size. Name src: FNV PDB
  U32 compframeoffset;        // compressed frame offset. Name src: FNV PDB
  U32 compframekey;           // if this frame a key frame. Name src: FNV PDB
  
  U32 skippedlastblit;        // skipped last frame?. Name src: FNV PDB

  U32 playingtracks;          // how many tracks are playing. Name src: FNV PDB
  BINKSND PTR4* bsnd;         // SND structures. Name src: FNV PDB
  S32 PTR4* trackindexes;     // track indexes. Name src: FNV PDB

  BUNDLEPOINTERS bunp;        // pointers to internal temporary memory. Name src: FNV PDB

  U32 changepercent;          // how much roughly did the current frame change?. Name src: FNV PDB

  void PTR4* preloadptr;      // preloaded compressed frame data. Name src: FNV PDB
  U32* frameoffsets;          // offsets of each of the frames. Name src: FNV PDB

  BINKIO bio;                 // IO structure (should be the last element). Name src: FNV PDB
  U8 PTR4* ioptr;             // io buffer ptr. Name src: FNV PDB
  U32 iosize;                 // io buffer size. Name src: FNV PDB
  U32 decompwidth;            // width not include scaling. Name src: FNV PDB
  U32 decompheight;           // height not include scaling. Name src: FNV PDB

  U32 PTR4* tracksizes;       // largest single frame of track. Name src: FNV PDB
  U32 PTR4* tracktypes;       // type of each sound track. Name src: FNV PDB
  S32 PTR4* trackIDs;         // external track numbers. Name src: FNV PDB

  U32 numrects;               // number of rects from BinkGetRects. Name src: FNV PDB

  U32 playedframes;           // how many frames have we played. Name src: FNV PDB
  U32 firstframetime;         // very first frame start. Name src: FNV PDB
  U32 startblittime;          // start of blit period. Name src: FNV PDB
  U32 startsynctime;          // start of synched time. Name src: FNV PDB
  U32 startsyncframe;         // frame of startsynctime. Name src: FNV PDB
  U32 twoframestime;          // two frames worth of time. Name src: FNV PDB

  U32 slowestframetime;       // slowest frame in ms. Name src: FNV PDB
  U32 slowestframe;           // slowest frame number. Name src: FNV PDB
  U32 slowest2frametime;      // second slowest frame in ms. Name src: FNV PDB
  U32 slowest2frame;          // second slowest frame. Name src: FNV PDB

  U32 totalmem;               // total memory used. Name src: FNV PDB
  U32 timevdecomp;            // total time decompressing video. Name src: FNV PDB
  U32 timeadecomp;            // total time decompressing audio. Name src: FNV PDB
  U32 timeblit;               // total time blitting. Name src: FNV PDB
  U32 timeopen;               // total open time. Name src: FNV PDB

  U32 fileframerate;          // frame rate originally in the file. Name src: FNV PDB
  U32 fileframeratediv;  // Name src: FNV PDB

  U32 runtimeframes;          // max frames for runtime analysis. Name src: FNV PDB
  S32 rtindex;                // index of where we are in the runtime frames. Name src: FNV PDB
  U32 PTR4* rtframetimes;     // start times for runtime frames. Name src: FNV PDB
  U32 PTR4* rtadecomptimes;   // decompress times for runtime frames. Name src: FNV PDB
  U32 PTR4* rtvdecomptimes;   // decompress times for runtime frames. Name src: FNV PDB
  U32 PTR4* rtblittimes;      // blit times for runtime frames. Name src: FNV PDB
  U32 PTR4* rtreadtimes;      // read times for runtime frames. Name src: FNV PDB
  U32 PTR4* rtidlereadtimes;  // idle read times for runtime frames. Name src: FNV PDB
  U32 PTR4* rtthreadreadtimes;// thread read times for runtime frames. Name src: FNV PDB

  U32 lastblitflags;          // flags used on last blit. Name src: FNV PDB
  U32 lastdecompframe;        // last frame number decompressed. Name src: FNV PDB
  U32 lastfinisheddoframe;    // time that the last do frame finished. Name src: FNV PDB

  U32 lastresynctime;         // last loop point that we did a resync on. Name src: FNV PDB
  U32 doresync;               // should we do a resync in the next doframe?. Name src: FNV PDB

  U32 soundskips;             // number of sound stops. Name src: FNV PDB
  U32 skipped_status_this_frame;//0=not checked this frame, 1=no skip, 2=skip. Name src: FNV PDB
  U32 very_delayed;           // is this frame more than 725 ms late?. Name src: FNV PDB
  U32 skippedblits;           // how many blits were skipped. Name src: FNV PDB

  U32 skipped_in_a_row;  // Name src: FNV PDB
  U32 paused_sync_diff;       // sync delta at the time of a pause. Name src: FNV PDB
  U32 last_time_almost_empty; // time of last almost empty IO buffer. Name src: FNV PDB
  U32 last_read_count;        // counter to keep track of the last bink IO. Name src: FNV PDB
  U32 last_sound_count;       // counter to keep track of the last bink sound. Name src: FNV PDB
  U32 snd_callback_buffer[16]; // buffer for background sound callback. Name src: FNV PDB
  S32 allkeys;                // are all frames keyframes?. Name src: FNV PDB
  BINKFRAMEBUFFERS * allocatedframebuffers; // pointer to internally allocated buffers. Name src: FNV PDB

} BINK;


// Type location src: inferred.
typedef struct BINKSUMMARY {
  U32 Width;                  // Width of frames. Name src: inferred
  U32 Height;                 // Height of frames. Name src: inferred
  U32 TotalTime;              // total time (ms). Name src: inferred
  U32 FileFrameRate;          // frame rate. Name src: inferred
  U32 FileFrameRateDiv;       // frame rate divisor. Name src: inferred
  U32 FrameRate;              // frame rate. Name src: inferred
  U32 FrameRateDiv;           // frame rate divisor. Name src: inferred
  U32 TotalOpenTime;          // Time to open and prepare for decompression. Name src: inferred
  U32 TotalFrames;            // Total Frames. Name src: inferred
  U32 TotalPlayedFrames;      // Total Frames played. Name src: inferred
  U32 SkippedFrames;          // Total number of skipped frames. Name src: inferred
  U32 SkippedBlits;           // Total number of skipped blits. Name src: inferred
  U32 SoundSkips;             // Total number of sound skips. Name src: inferred
  U32 TotalBlitTime;          // Total time spent blitting. Name src: inferred
  U32 TotalReadTime;          // Total time spent reading. Name src: inferred
  U32 TotalVideoDecompTime;   // Total time spent decompressing video. Name src: inferred
  U32 TotalAudioDecompTime;   // Total time spent decompressing audio. Name src: inferred
  U32 TotalIdleReadTime;      // Total time spent reading while idle. Name src: inferred
  U32 TotalBackReadTime;      // Total time spent reading in background. Name src: inferred
  U32 TotalReadSpeed;         // Total io speed (bytes/second). Name src: inferred
  U32 SlowestFrameTime;       // Slowest single frame time (ms). Name src: inferred
  U32 Slowest2FrameTime;      // Second slowest single frame time (ms). Name src: inferred
  U32 SlowestFrameNum;        // Slowest single frame number. Name src: inferred
  U32 Slowest2FrameNum;       // Second slowest single frame number. Name src: inferred
  U32 AverageDataRate;        // Average data rate of the movie. Name src: inferred
  U32 AverageFrameSize;       // Average size of the frame. Name src: inferred
  U32 HighestMemAmount;       // Highest amount of memory allocated. Name src: inferred
  U32 TotalIOMemory;          // Total extra memory allocated. Name src: inferred
  U32 HighestIOUsed;          // Highest extra memory actually used. Name src: inferred
  U32 Highest1SecRate;        // Highest 1 second rate. Name src: inferred
  U32 Highest1SecFrame;       // Highest 1 second start frame. Name src: inferred
} BINKSUMMARY;


// Type location src: inferred.
typedef struct BINKREALTIME {
  U32 FrameNum;               // Current frame number. Name src: inferred
  U32 FrameRate;              // frame rate. Name src: inferred
  U32 FrameRateDiv;           // frame rate divisor. Name src: inferred
  U32 Frames;                 // frames in this sample period. Name src: inferred
  U32 FramesTime;             // time is ms for these frames. Name src: inferred
  U32 FramesVideoDecompTime;  // time decompressing these frames. Name src: inferred
  U32 FramesAudioDecompTime;  // time decompressing these frames. Name src: inferred
  U32 FramesReadTime;         // time reading these frames. Name src: inferred
  U32 FramesIdleReadTime;     // time reading these frames at idle. Name src: inferred
  U32 FramesThreadReadTime;   // time reading these frames in background. Name src: inferred
  U32 FramesBlitTime;         // time blitting these frames. Name src: inferred
  U32 ReadBufferSize;         // size of read buffer. Name src: inferred
  U32 ReadBufferUsed;         // amount of read buffer currently used. Name src: inferred
  U32 FramesDataRate;         // data rate for these frames. Name src: inferred
} BINKREALTIME;

#define BINKMARKER1 'fKIB'
#define BINKMARKER2 'gKIB'    // new Bink files use this tag
#define BINKMARKER3 'hKIB'    // newer Bink files use this tag
#define BINKMARKER4 'iKIB'    // even newer Bink files use this tag

// Type location src: inferred.
typedef struct BINKHDR {
  U32 Marker;                 // Bink marker. Name src: inferred
  U32 Size;                   // size of the file-8. Name src: inferred
  U32 Frames;                 // Number of frames (1 based, 100 = 100 frames). Name src: inferred
  U32 LargestFrameSize;       // Size in bytes of largest frame. Name src: inferred
  U32 InternalFrames;         // Number of internal frames. Name src: inferred

  U32 Width;                  // Width (1 based, 640 for example). Name src: inferred
  U32 Height;                 // Height (1 based, 480 for example). Name src: inferred
  U32 FrameRate;              // frame rate. Name src: inferred
  U32 FrameRateDiv;           // frame rate divisor (framerate/frameratediv=fps). Name src: inferred

  U32 Flags;                  // height compression options. Name src: inferred
  U32 NumTracks;              // number of tracks. Name src: inferred
} BINKHDR;

#define BINKYAINVERT          0x00000800L // Reverse Y and A planes when blitting (for debugging)
#define BINKFRAMERATE         0x00001000L // Override fr (call BinkFrameRate first)
#define BINKPRELOADALL        0x00002000L // Preload the entire animation
#define BINKSNDTRACK          0x00004000L // Set the track number to play
#define BINKOLDFRAMEFORMAT    0x00008000L // using the old Bink frame format (internal use only)
#define BINKRBINVERT          0x00010000L // use reversed R and B planes (internal use only)
#define BINKGRAYSCALE         0x00020000L // Force Bink to use grayscale
//#define BINKNOMMX             0x00040000L // Don't use MMX
#define BINKNOSKIP            0x00080000L // Don't skip frames if falling behind
#define BINKALPHA             0x00100000L // Decompress alpha plane (if present)
#define BINKNOFILLIOBUF       0x00200000L // Don't Fill the IO buffer (in BinkOpen and BinkCopyTo)
#define BINKSIMULATE          0x00400000L // Simulate the speed (call BinkSim first)
#define BINKFILEHANDLE        0x00800000L // Use when passing in a file handle
#define BINKIOSIZE            0x01000000L // Set an io size (call BinkIOSize first)
#define BINKIOPROCESSOR       0x02000000L // Set an io processor (call BinkIO first)
#define BINKFROMMEMORY        0x04000000L // Use when passing in a pointer to the file
#define BINKNOTHREADEDIO      0x08000000L // Don't use a background thread for IO
#define BINKNOFRAMEBUFFERS    0x00000400L // Don't allocate internal frame buffers - application must call BinkRegisterFrameBuffers
#define BINKNOYPLANE          0x00000200L // Don't decompress the Y plane (internal flag)
#define BINKRUNNINGASYNC      0x00000100L // This frame is decompressing asynchronously

#define BINKSURFACEFAST       0x00000000L
#define BINKSURFACESLOW       0x08000000L
#define BINKSURFACEDIRECT     0x04000000L

#define BINKCOPYALL           0x80000000L // copy all pixels (not just changed)
#define BINKCOPY2XH           0x10000000L // Force doubling height scaling
#define BINKCOPY2XHI          0x20000000L // Force interleaving height scaling
#define BINKCOPY2XW           0x30000000L // copy the width zoomed by two
#define BINKCOPY2XWH          0x40000000L // copy the width and height zoomed by two
#define BINKCOPY2XWHI         0x50000000L // copy the width and height zoomed by two
#define BINKCOPY1XI           0x60000000L // copy the width and height zoomed by two
#define BINKCOPYNOSCALING     0x70000000L // Force scaling off

//#define BINKNOFILLIOBUF     0x00200000L  // Don't Fill the IO buffer (in BinkOpen and BinkCopyTo)
//#define BINKALPHA           0x00100000L // Decompress alpha plane (if present)
//#define BINKNOSKIP          0x00080000L // don't skip the blit if behind in sound
//#define BINKNOMMX           0x00040000L // No MMX
//#define BINKGRAYSCALE       0x00020000L // force Bink to use grayscale
//#define BINKRBINVERT        0x00010000L // use reversed R and B planes

#define BINKSURFACEP8          0
#define BINKSURFACE24          1
#define BINKSURFACE24R         2
#define BINKSURFACE32          3
#define BINKSURFACE32R         4
#define BINKSURFACE32A         5
#define BINKSURFACE32RA        6
#define BINKSURFACE4444        7
#define BINKSURFACE5551        8
#define BINKSURFACE555         9
#define BINKSURFACE565        10
#define BINKSURFACE655        11
#define BINKSURFACE664        12
#define BINKSURFACEYUY2       13
#define BINKSURFACEUYVY       14
#define BINKSURFACEYV12       15
#define BINKSURFACEMASK       15

#define BINKGOTOQUICK          1
#define BINKGOTOQUICKSOUND     2

#define BINKGETKEYPREVIOUS     0
#define BINKGETKEYNEXT         1
#define BINKGETKEYCLOSEST      2
#define BINKGETKEYNOTEQUAL   128

RADEXPFUNC void PTR4* RADEXPLINK BinkLogoAddress(void);

RADEXPFUNC void RADEXPLINK BinkSetError(const char PTR4* err);
RADEXPFUNC char PTR4* RADEXPLINK BinkGetError(void);

RADEXPFUNC HBINK RADEXPLINK BinkOpen(const char PTR4* name,U32 flags);

RADEXPFUNC void RADEXPLINK BinkGetFrameBuffersInfo( HBINK bink, BINKFRAMEBUFFERS * fbset );
RADEXPFUNC void RADEXPLINK BinkRegisterFrameBuffers( HBINK bink, BINKFRAMEBUFFERS * fbset );
RADEXPFUNC S32  RADEXPLINK BinkDoFrame(HBINK bnk);
RADEXPFUNC void RADEXPLINK BinkNextFrame(HBINK bnk);
RADEXPFUNC S32  RADEXPLINK BinkWait(HBINK bnk);
RADEXPFUNC void RADEXPLINK BinkClose(HBINK bnk);
RADEXPFUNC S32  RADEXPLINK BinkPause(HBINK bnk,S32 pause);
RADEXPFUNC S32  RADEXPLINK BinkCopyToBuffer(HBINK bnk,void* dest,S32 destpitch,U32 destheight,U32 destx,U32 desty,U32 flags);
RADEXPFUNC S32  RADEXPLINK BinkCopyToBufferRect(HBINK bnk,void* dest,S32 destpitch,U32 destheight,U32 destx,U32 desty,U32 srcx, U32 srcy, U32 srcw, U32 srch, U32 flags);
RADEXPFUNC S32  RADEXPLINK BinkGetRects(HBINK bnk,U32 flags);
RADEXPFUNC void RADEXPLINK BinkGoto(HBINK bnk,U32 frame,S32 flags);  // use 1 for the first frame
RADEXPFUNC U32  RADEXPLINK BinkGetKeyFrame(HBINK bnk,U32 frame,S32 flags);

RADEXPFUNC S32  RADEXPLINK BinkSetVideoOnOff(HBINK bnk,S32 onoff);
RADEXPFUNC S32  RADEXPLINK BinkSetSoundOnOff(HBINK bnk,S32 onoff);
RADEXPFUNC void RADEXPLINK BinkSetVolume(HBINK bnk, U32 trackid, S32 volume);
RADEXPFUNC void RADEXPLINK BinkSetPan(HBINK bnk,U32 trackid, S32 pan);
RADEXPFUNC void RADEXPLINK BinkSetMixBins(HBINK bnk,U32 trackid, U32 PTR4* mix_bins, U32 total);
RADEXPFUNC void RADEXPLINK BinkSetMixBinVolumes(HBINK bnk,U32 trackid, U32 PTR4* vol_mix_bins, S32 PTR4* volumes, U32 total);
RADEXPFUNC void RADEXPLINK BinkService(HBINK bink);

RADEXPFUNC S32  RADEXPLINK BinkShouldSkip(HBINK bink);

RADEXPFUNC void RADEXPLINK BinkGetPalette( void * out_pal );

#define BINKBGIOSUSPEND 1
#define BINKBGIORESUME  2
#define BINKBGIOWAIT    0x80000000

RADEXPFUNC S32  RADEXPLINK BinkControlBackgroundIO(HBINK bink,U32 control);
RADEXPFUNC S32 RADEXPLINK BinkStartAsyncThread( S32 thread_num, void const * param );
RADEXPFUNC S32  RADEXPLINK BinkDoFrameAsync(HBINK bink, U32 yplane_thread_num, U32 other_work_thread_num );
RADEXPFUNC S32  RADEXPLINK BinkDoFrameAsyncWait(HBINK bink, S32 us);
RADEXPFUNC S32 RADEXPLINK BinkRequestStopAsyncThread( S32 thread_num );
RADEXPFUNC S32 RADEXPLINK BinkWaitStopAsyncThread( S32 thread_num );


typedef struct BINKTRACK PTR4* HBINKTRACK;

// Type location src: inferred.
typedef struct BINKTRACK
{
  U32 Frequency;  // Name src: inferred
  U32 Bits;  // Name src: inferred
  U32 Channels;  // Name src: inferred
  U32 MaxSize;  // Name src: inferred

  HBINK bink;  // Name src: inferred
  UINTa sndcomp;  // Name src: inferred
  S32 trackindex;  // Name src: inferred
} BINKTRACK;


RADEXPFUNC HBINKTRACK RADEXPLINK BinkOpenTrack(HBINK bnk,U32 trackindex);
RADEXPFUNC void RADEXPLINK BinkCloseTrack(HBINKTRACK bnkt);
RADEXPFUNC U32  RADEXPLINK BinkGetTrackData(HBINKTRACK bnkt,void PTR4* dest);

RADEXPFUNC U32  RADEXPLINK BinkGetTrackType(HBINK bnk,U32 trackindex);
RADEXPFUNC U32  RADEXPLINK BinkGetTrackMaxSize(HBINK bnk,U32 trackindex);
RADEXPFUNC U32  RADEXPLINK BinkGetTrackID(HBINK bnk,U32 trackindex);

RADEXPFUNC void RADEXPLINK BinkGetSummary(HBINK bnk,BINKSUMMARY PTR4* sum);
RADEXPFUNC void RADEXPLINK BinkGetRealtime(HBINK bink,BINKREALTIME PTR4* run,U32 frames);

RADEXPFUNC void RADEXPLINK BinkSetSoundTrack(U32 total_tracks, U32 PTR4* tracks);
RADEXPFUNC void RADEXPLINK BinkSetIO(BINKIOOPEN io);
RADEXPFUNC void RADEXPLINK BinkSetFrameRate(U32 forcerate,U32 forceratediv);
RADEXPFUNC void RADEXPLINK BinkSetSimulate(U32 sim);
RADEXPFUNC void RADEXPLINK BinkSetIOSize(U32 iosize);

RADEXPFUNC S32  RADEXPLINK BinkSetSoundSystem(BINKSNDSYSOPEN open, UINTa param);

#define BINK_CPU_MMX   1
#define BINK_CPU_3DNOW 2
#define BINK_CPU_SSE   4
#define BINK_CPU_SSE2  8

RADEXPFUNC S32 RADEXPLINK BinkControlPlatformFeatures( S32 use, S32 dont_use );

RADEXPFUNC BINKSNDOPEN RADEXPLINK BinkOpenDirectSound(UINTa param); // don't call directly
#define BinkSoundUseDirectSound(lpDS) BinkSetSoundSystem(BinkOpenDirectSound,(UINTa)lpDS)

RADEXPFUNC BINKSNDOPEN RADEXPLINK BinkOpenWaveOut(UINTa param); // don't call directly
#define BinkSoundUseWaveOut() BinkSetSoundSystem(BinkOpenWaveOut,0)

RADEXPFUNC BINKSNDOPEN RADEXPLINK BinkOpenMiles(UINTa param); // don't call directly
#define BinkSoundUseMiles(hdigdriver) BinkSetSoundSystem(BinkOpenMiles,(UINTa)hdigdriver)

#ifdef XENON
RADEXPFUNC BINKSNDOPEN RADEXPLINK BinkOpenXAudio(UINTa param); // don't call directly
#define BinkSoundUseXAudio() BinkSetSoundSystem(BinkOpenXAudio,0)
#endif

RADEXPFUNC S32 RADEXPLINK BinkDX8SurfaceType(void* lpD3Ds);
RADEXPFUNC S32 RADEXPLINK BinkDX9SurfaceType(void* lpD3Ds);

typedef struct BINKBUFFER * HBINKBUFFER;

#define BINKBUFFERSTRETCHXINT    0x80000000
#define BINKBUFFERSTRETCHX       0x40000000
#define BINKBUFFERSHRINKXINT     0x20000000
#define BINKBUFFERSHRINKX        0x10000000
#define BINKBUFFERSTRETCHYINT    0x08000000
#define BINKBUFFERSTRETCHY       0x04000000
#define BINKBUFFERSHRINKYINT     0x02000000
#define BINKBUFFERSHRINKY        0x01000000
#define BINKBUFFERSCALES         0xff000000
#define BINKBUFFERRESOLUTION     0x00800000

// Type location src: inferred.
typedef struct BINKBUFFER {
  U32 Width;  // Name src: inferred
  U32 Height;  // Name src: inferred
  U32 WindowWidth;  // Name src: inferred
  U32 WindowHeight;  // Name src: inferred
  U32 SurfaceType;  // Name src: inferred
  void* Buffer;  // Name src: inferred
  S32 BufferPitch;  // Name src: inferred
  S32 ClientOffsetX;  // Name src: inferred
  S32 ClientOffsetY;  // Name src: inferred
  U32 ScreenWidth;  // Name src: inferred
  U32 ScreenHeight;  // Name src: inferred
  U32 ScreenDepth;  // Name src: inferred
  U32 ExtraWindowWidth;  // Name src: inferred
  U32 ExtraWindowHeight;  // Name src: inferred
  U32 ScaleFlags;  // Name src: inferred
  U32 StretchWidth;  // Name src: inferred
  U32 StretchHeight;  // Name src: inferred

  S32 surface;  // Name src: inferred
  void* ddsurface;  // Name src: inferred
  void* ddclipper;  // Name src: inferred
  S32 destx,desty;  // Name src: inferred
  S32 wndx,wndy;  // Name src: inferred
  void* wnd;  // Name src: inferred
  S32 minimized;  // Name src: inferred
  S32 ddoverlay;  // Name src: inferred
  S32 ddoffscreen;  // Name src: inferred
  S32 lastovershow;  // Name src: inferred

  S32 issoftcur;  // Name src: inferred
  U32 cursorcount;  // Name src: inferred
  void* buffertop;  // Name src: inferred
  U32 type;  // Name src: inferred
  S32 noclipping;  // Name src: inferred

  S32 loadeddd;  // Name src: inferred
  S32 loadedwin;  // Name src: inferred

  void* dibh;  // Name src: inferred
  void* dibbuffer;  // Name src: inferred
  S32 dibpitch;  // Name src: inferred
  void* dibinfo;  // Name src: inferred
  void* dibdc;  // Name src: inferred
  void* diboldbitmap;  // Name src: inferred

} BINKBUFFER;

#define BINKBUFFERAUTO                0
#define BINKBUFFERPRIMARY             1
#define BINKBUFFERDIBSECTION          2
#define BINKBUFFERYV12OVERLAY         3
#define BINKBUFFERYUY2OVERLAY         4
#define BINKBUFFERUYVYOVERLAY         5
#define BINKBUFFERYV12OFFSCREEN       6
#define BINKBUFFERYUY2OFFSCREEN       7
#define BINKBUFFERUYVYOFFSCREEN       8
#define BINKBUFFERRGBOFFSCREENVIDEO   9
#define BINKBUFFERRGBOFFSCREENSYSTEM 10
#define BINKBUFFERLAST               10
#define BINKBUFFERTYPEMASK           31

RADEXPFUNC HBINKBUFFER RADEXPLINK BinkBufferOpen( void* /*HWND*/ wnd, U32 width, U32 height, U32 bufferflags);
RADEXPFUNC S32 RADEXPLINK BinkBufferSetHWND( HBINKBUFFER buf, void* /*HWND*/ newwnd);
RADEXPFUNC S32 RADEXPLINK BinkDDSurfaceType(void PTR4* lpDDS);
RADEXPFUNC S32 RADEXPLINK BinkIsSoftwareCursor(void PTR4* lpDDSP, void* /*HCURSOR*/ cur);
RADEXPFUNC S32 RADEXPLINK BinkCheckCursor(void* /*HWND*/ wnd,S32 x,S32 y,S32 w,S32 h);
RADEXPFUNC S32 RADEXPLINK BinkBufferSetDirectDraw(void PTR4* lpDirectDraw, void PTR4* lpPrimary);
RADEXPFUNC void RADEXPLINK BinkBufferClose( HBINKBUFFER buf);
RADEXPFUNC S32 RADEXPLINK BinkBufferLock( HBINKBUFFER buf);
RADEXPFUNC S32 RADEXPLINK BinkBufferUnlock( HBINKBUFFER buf);
RADEXPFUNC void RADEXPLINK BinkBufferSetResolution( S32 w, S32 h, S32 bits);
RADEXPFUNC void RADEXPLINK BinkBufferCheckWinPos( HBINKBUFFER buf, S32 PTR4* NewWindowX, S32 PTR4* NewWindowY);
RADEXPFUNC S32 RADEXPLINK BinkBufferSetOffset( HBINKBUFFER buf, S32 destx, S32 desty);
RADEXPFUNC void RADEXPLINK BinkBufferBlit( HBINKBUFFER buf, BINKRECT PTR4* rects, U32 numrects );
RADEXPFUNC S32 RADEXPLINK BinkBufferSetScale( HBINKBUFFER buf, U32 w, U32 h);
RADEXPFUNC char PTR4* RADEXPLINK BinkBufferGetDescription( HBINKBUFFER buf);
RADEXPFUNC char PTR4* RADEXPLINK BinkBufferGetError();
RADEXPFUNC void RADEXPLINK BinkRestoreCursor(S32 checkcount);
RADEXPFUNC S32 RADEXPLINK BinkBufferClear(HBINKBUFFER buf, U32 RGB);

typedef void PTR4* (RADLINK PTR4* BINKMEMALLOC) (U32 bytes);
typedef void       (RADLINK PTR4* BINKMEMFREE)  (void PTR4* ptr);

RADEXPFUNC void RADEXPLINK BinkSetMemory(BINKMEMALLOC a,BINKMEMFREE f);

RADDEFEND

#endif