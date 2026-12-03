#ifndef TH128_SOUND_UPDATE_BATCH_HPP
#define TH128_SOUND_UPDATE_BATCH_HPP

#include <windows.h>

struct SubTrackInfo {
    unsigned char pad00[0x1c];
    int field1c;                    // +0x1c
};

struct SubTrackEntry {
    unsigned char data[0x34];
};

struct SubStream {
    unsigned char pad00[0x90];
    SubTrackInfo *info;             // +0x90

    void Open(SubTrackEntry *entry, int flag); // 0x46dad0
};

struct SubBgmPlayer {
    virtual ~SubBgmPlayer();        // vtable[0]
    int pad04;                      // +0x04
    int pad08;                      // +0x08
    SubStream *stream;              // +0x0c
    int pad10;                      // +0x10
    int fadeCur;                    // +0x14
    int fadeMax;                    // +0x18
    int fadeFlag;                   // +0x1c
    unsigned char pad20[0x58];
    int field78;                    // +0x78

    void SetVolume(int vol);        // 0x46d290
    int Sub46d8b0();                // 0x46d8b0
    int Sub46d1a0();                // 0x46d1a0
    int Sub46ce90(int pos, int flag); // 0x46ce90
    void Sub46d200();               // 0x46d200
    void Sub46d310(int flag);       // 0x46d310
    void Sub46cca0();               // 0x46cca0
    void Sub46d3a0();               // 0x46d3a0
    void Sub46d420();               // 0x46d420
};

struct SubDsBufferVtbl {
    void *pad[9];
    HRESULT (__stdcall *GetStatus)(void *self, DWORD *status); // +0x24
    void *pad2[8];
    HRESULT (__stdcall *Stop)(void *self);                     // +0x48
};

struct SubDsBuffer {
    SubDsBufferVtbl *vtbl;
};

struct SubSfxSlot {
    SubDsBuffer *buf;               // +0x00
    int pad04[4];                   // +0x04..+0x13
    DWORD playing;                  // +0x14 (total 0x18 = 24 bytes)

    void Play(int pan);             // 0x458b70
};

struct SubSoundCmd {
    int type;                       // +0x00
    int param;                      // +0x04
    int state;                      // +0x08
    char name[0x100];               // +0x0c..+0x10b (total 0x10c = 0x43 dwords)
};

struct SubSoundManager {
    unsigned char pad00[0x10];      // +0x0000 (0x4d5a68)
    int threadActive;               // +0x0010 (0x4d5a78)
    DWORD threadId;                 // +0x0014 (0x4d5a7c)
    HANDLE threadHandle;            // +0x0018 (0x4d5a80)
    int pad1c;                      // +0x001c (0x4d5a84)
    int sfxQueueId[12];             // +0x0020 (0x4d5a88..0x4d5ab7)
    int sfxQueueCount[12];          // +0x0050 (0x4d5ab8..0x4d5ae7)
    int sfxQueuePan[12][128];       // +0x0080 (0x4d5ae8..0x4d72e7)
    unsigned char pad1880[0x104];   // +0x1880..+0x1983
    SubTrackEntry *trackTable;      // +0x1984 (0x4d73ec)
    SubSfxSlot sfxSlots[86];        // +0x1988 (0x4d73f0..0x4d7bff, 86*24=0x810)
    unsigned char pad2198[0x14];    // +0x2198..+0x21ab
    SubSoundCmd cmds[32];           // +0x21ac (0x4d7c14..0x4d9d93, 32*0x10c=0x2180)
    char bgmNames[16][256];         // +0x432c (0x4d9d94..0x4dad93)
    unsigned char pad532c[0x100];   // +0x532c..+0x542b
    SubBgmPlayer *bgm;              // +0x542c (0x4dae94)
    HANDLE bgmEvent;                // +0x5430 (0x4dae98)
    unsigned char pad5434[0x20];    // +0x5434..+0x5453
    int bgmVol;                     // +0x5454 (0x4daebc)

    void StopBgm();                 // 0x458210
    int Update();                   // 0x458620
};

struct SubSupervisor {
    unsigned char pad00[0x1eb];     // +0x000 (0x4d2e60)
    unsigned char bgmEnabled;       // +0x1eb (0x4d304b)
    unsigned char sfxEnabled;       // +0x1ec (0x4d304c)
    unsigned char pad1ed[0x1b];
    unsigned char flags208;         // +0x208 (0x4d3068)
    unsigned char pad209[0x38f];
    unsigned int supFlags;          // +0x598 (0x4d33f8)
    unsigned char pad59c[0x384];
    CRITICAL_SECTION soundCs;       // +0x920 (0x4d3780)
    unsigned char pad938[0x0b];
    unsigned char soundCsDepth;     // +0x943 (0x4d37a3)
};

extern SubSupervisor g_SubSup;              // 0x4d2e60
extern SubSoundManager g_SubSoundMgr;       // 0x4d5a68

void __stdcall SubLoadBgm(const char *name, int p); // 0x457ec0
int SubCheck4580c0();                               // 0x4580c0
int __stdcall SubFindTrack(void *mgr, const char *name); // 0x457c40
void __cdecl SubDebugLog(const char *fmt, ...);     // 0x4591a0

#endif
