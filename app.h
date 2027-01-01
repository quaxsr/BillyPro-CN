// ============================================================
//  app.h  -  BillyPro 共享声明头（拆分第 0 步）
//  只做等价搬运：ID 宏 / 类型 / 全局变量 / 函数原型
//  原先集中写在 BillyPro.cpp 顶部的声明，这里集中一次，
//  后续拆文件时各编译单元只 #include 本头即可。
//  定义（变量初始化、函数体）仍留在 BillyPro.cpp。
// ============================================================
#pragma once

#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <windowsx.h>
#include <commctrl.h>
#include <shlobj.h>
#include <shellapi.h>
#include <uxtheme.h>
#include <wincodec.h>
#include <commdlg.h>
#include <cmath>
#include <cwchar>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
#include <map>
#include "bass.h"
#include "Resource.h"

// DTS decoding via dcadec
extern "C" {
#include "dca_context.h"
#include "dca_frame.h"
}

#pragma comment(lib, "Comctl32.lib")
#pragma comment(lib, "Imm32.lib")
#pragma comment(lib, "Shell32.lib")
#pragma comment(lib, "Ole32.lib")
#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "Uxtheme.lib")
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "Comdlg32.lib")
#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "winhttp.lib")
#pragma comment(lib, "runtimeobject.lib")
#include <winhttp.h>
#include <dwmapi.h>
#include <shobjidl.h>
#include <imm.h>

// SMTC (System Media Transport Controls) for lock screen / media overlay
#include <winrt/base.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.h>
#include <winrt/Windows.Storage.Streams.h>
#include <SystemMediaTransportControlsInterop.h>

// libFLAC decoder
#include <FLAC/stream_decoder.h>
#include <FLAC/metadata.h>

// ============================================================
//  IDs
// ============================================================
#define ID_LISTBOX          101
#define ID_BTN_PLAYPAUSE    103
#define ID_BTN_PAUSE        116
#define ID_BTN_STOP         104
#define ID_VOLUMECANVAS     105
#define ID_VOL_PCT          112
#define ID_SEEKCANVAS       106
#define ID_TIME_CURRENT     107
#define ID_TIME_TOTAL       108
#define ID_TIME_REMAIN      111
#define ID_STATUSBAR        120
#define ID_BTN_SHUFFLE      121
#define ID_BTN_REPEAT       122
#define ID_BTN_MEDIA        126
#define ID_BTN_BACK         128
#define IDM_OPTIONS         2401
#define IDM_OPTIONS_SHOW    2402

// Context menu
#define IDC_CTX_PLAY        301
#define IDC_CTX_REMOVE      302
#define IDC_CTX_PROPERTIES    303  // Windows shell Properties
#define IDC_CTX_AUDIOINFO     304  // Our custom audio info dialog
#define IDC_CTX_OPENLOCATION  305  // Open containing folder in Explorer
#define IDC_CTX_FAV_ADD       306  // Add to Favorites
#define IDC_CTX_FAV_REMOVE    307  // Remove from Favorites
#define IDC_CTX_PL_NEW        308  // Add to new playlist
#define IDC_CTX_PL_BASE       310  // 310..399 = existing playlists
#define IDC_CTX_HOTKEY        309  // Bind global/local hotkey (soundboard)

// Library menu
#define IDM_LIB_FAVORITES     2501
#define IDM_LIB_PL_MANAGE     2502
#define IDM_LIB_RADIO         2503
#define IDM_LIB_PL_BASE       2510  // 2510..2599 = playlist entries

// Internet Radio dialog
#define ID_RADIO_SEARCH       440
#define ID_RADIO_QUERY        441
#define ID_RADIO_LIST         442
#define ID_RADIO_PLAY         443
#define ID_RADIO_STOP         444
#define ID_RADIO_CLOSE        445
#define ID_RADIO_STATUS       446
#define ID_RADIO_GENRE        447

// Search dialog
#define ID_SEARCH_EDIT      201
#define ID_SEARCH_LIST      202
#define ID_SEARCH_OK        203
#define ID_SEARCH_CANCEL    204
#define ID_SEARCH_SAVEPL    205

// Audio info dialog
#define ID_INFO_ARTWORK     401
#define ID_INFO_CLOSE       403
#define ID_INFO_SAVE_ART    404
#define ID_INFO_REPLACE_ART 405
// Metadata edit fields
#define ID_INFO_TITLE       410
#define ID_INFO_ARTIST      411
#define ID_INFO_ALBUM       412
#define ID_INFO_YEAR        413
#define ID_INFO_TRACK       414
#define ID_INFO_GENRE       415
#define ID_INFO_SAVE_TAGS   416
#define ID_INFO_DISCOGS     417

// Discogs tag browser dialog
#define ID_DCG_ARTIST       420
#define ID_DCG_TITLE        421
#define ID_DCG_SEARCH       422
#define ID_DCG_LIST         423
#define ID_DCG_APPLY        424
#define ID_DCG_CLOSE        425
#define ID_DCG_TOKEN        426
#define ID_DCG_STATUS       427
#define ID_DCG_HELP         428
#define ID_DCG_OPEN_URL     429
#define ID_DCG_ARTWORK      430
#define ID_DCG_FILLALL      431

#define IDT_PLAYBACK        1
#define IDT_SEEK_REPEAT     2
#define IDT_PEAK_DECAY      3   // volume peak meter decay
#define IDT_PEAK_METER      4   // audio peak meter always-running
#define IDT_RADIO_META      6   // poll ICY metadata for radio streams
#define IDT_RADIO_DEBOUNCE  7   // auto-search after typing pause
#define IDC_RADIO_FAV       448
#define IDC_RADIO_UNFAV     449
#define IDC_RADIO_PRESET_BASE 460  // 460..479 = genre preset buttons
#define IDT_STATUS_SCROLL   5   // status bar text scroll
#define WM_PLAYNEXT         (WM_APP + 1)
#define WM_TRAYICON         (WM_APP + 2)
#define ID_TRAY_RESTORE     601
#define ID_TRAY_EXIT        602
#ifndef IDC_STATIC
#define IDC_STATIC          (-1)
#endif

#define IDM_FILE_OPENFOLDER 2001
#define IDM_FILE_EXIT       2003
#define IDM_PLAY_PLAYPAUSE  2101
#define IDM_PLAY_STOP       2102
#define IDM_PLAY_NEXT       2103
#define IDM_PLAY_PREV       2104
#define IDM_PLAY_SHUFFLE    2105
#define IDM_PLAY_REPEAT     2106
// View menu
#define IDM_VIEW_COLUMNS        2203
#define ID_COLUMNVIEW           131
#define IDM_VIEW_DARKMODE       2201
#define IDM_VIEW_MODERN         2202
// Options extras
#define IDM_OPTIONS_FILEASSOC   2403
#define IDM_OPTIONS_MULTIINST   2404
// Hotkey IDs (for RegisterHotKey - must be unique)
#define ID_HOTKEY_PLAYPAUSE     801
#define ID_HOTKEY_NEXT          802
#define ID_HOTKEY_PREV          803
#define ID_HOTKEY_STOP          804
// Soundboard per-track hotkey slots (global hotkeys)
#define ID_HOTKEY_SND_BASE      820
#define SNDHK_MAX               128
// File association dialog controls
#define ID_ASSOC_LIST           701
#define ID_ASSOC_SELALL         702
#define ID_ASSOC_NONE           703
#define ID_ASSOC_APPLY          704
#define ID_ASSOC_CLOSE          705
// WM_COPYDATA payload ID for IPC (open file in existing instance)
#define COPYDATAID_OPENFILE     1

// Hotkey bind dialog controls ("[Hotkeys]" soundboard binding)
#define IDHK_GLOBAL   901
#define IDHK_LOCAL    902
#define IDHK_KEY      903
#define IDHK_CLEAR    904
#define IDHK_OK       905
#define IDHK_CANCEL   906

// Play-control (function) hotkeys
#define FNHK_COUNT          5
#define ID_HOTKEY_FN_BASE   960

// Mic output (soundboard) private window messages
#define MICOUT_WM_TAPLOST   (WM_APP + 96)   // cable device died during playback
#define MICOUT_WM_STARTHINT (WM_APP + 97)   // deferred guidance popup
#define MICOUT_WM_DEVFAIL   (WM_APP + 100)  // [中-2] mode-0 master: cable device failed (BASS_SYNC_DEV_FAIL)

// Taskbar thumbnail toolbar
#define THUMB_BTN_PLAY   0

// DTS Core sync words
#define DTS_SYNC_CORE_BE   0x7FFE8001u
#define DTS_SYNC_CORE_LE   0xFE7F0180u
#define DTS_SYNC_CORE_BE14  0x1FFFE800u
#define DTS_SYNC_CORE_LE14  0xFF1F00E8u

// ============================================================
//  Types
// ============================================================
struct Theme {
    COLORREF bg, bgList, text, textDim, accent, seekTrk, btnFace, btnBorder, btnSym;
};

struct Track { wchar_t path[MAX_PATH]; wchar_t display[MAX_PATH]; };
struct UndoRemove { Track t; int idx; };
struct MediaBrowserItem { wchar_t path[MAX_PATH]; wchar_t display[MAX_PATH]; bool isDir; };

struct DcaDecoder;
struct AudioInfoData;
struct DiscogsResult;

struct FlacDecoder {
    FLAC__StreamDecoder* dec;
    int      sampleRate;
    int      nChannels;
    int      bitsPerSample;
    FLAC__uint64 totalSamples;
    double   totalDuration;
    float*   pcmBuf;
    int      pcmLen;
    int      pcmPos;
    int      pcmCap;
    FLAC__uint64 samplesOut;
    wchar_t  encoder[128];  // encoder tag from VORBIS_COMMENT
};

// Column View definitions (used by SaveSettings/LoadSettings)
enum ColID {
    COL_NAME, COL_EXT, COL_DURATION, COL_PATH, COL_SIZE,
    COL_ARTIST, COL_TITLE, COL_ALBUM, COL_TRACK, COL_YEAR,
    COL_GENRE, COL_BITRATE, COL_SAMPLERATE, COL_CHANNELS,
    COL_COUNT
};

struct SoundHotkey {
    wchar_t path[MAX_PATH];
    bool    global;   // true: system-wide (RegisterHotKey)
    UINT    vk;
    UINT    mods;     // MOD_ALT | MOD_CONTROL | MOD_SHIFT | MOD_WIN
};

// 每个镜像目标设备的推流 tap（母流驻留设备本身不需要 tap）
struct MicOutTap { int dev; HSTREAM stream; DWORD fails; DWORD limit; };

struct BppPlaylist {
    std::wstring name;      // display name (filename without .bpp)
    std::wstring filePath;  // full path to .bpp file
};

enum BtnType { BTN_PLAY, BTN_PAUSE, BTN_STOP, BTN_SHUFFLE, BTN_REPEAT, BTN_MEDIA, BTN_BACK };

// ============================================================
//  Constants  (declared here, defined in BillyPro.cpp)
// ============================================================
extern const wchar_t CLASS_NAME[];
extern const wchar_t SEEK_CLASS[];
extern const wchar_t VOL_CLASS[];
extern const wchar_t APP_TITLE[];
extern const wchar_t APP_VERSION[];

extern const Theme LIGHT;
extern const Theme DARK;

// ============================================================
//  Globals  (declared here, defined in BillyPro.cpp)
// ============================================================
extern Theme   g_theme;

// Main window / controls
extern HWND g_hwnd;
extern HWND hListBox;
extern HWND hColumnHeader;
extern bool g_columnView;
extern bool g_rememberColumns;
extern HWND hPlayBtn;
extern HWND hPauseBtn;
extern HWND hStopBtn;
extern HWND hShuffleBtn;
extern HWND hRepeatBtn;
extern HWND hMediaBtn;
extern HWND hVolumeCanvas;
extern HWND hSeekCanvas;
extern HWND hTimeCur;
extern HWND hTimeTot;
extern HWND hTimeRemain;
extern HWND hVolPct;
extern HWND hStatus;
extern HWND hBackBtn;

// Playback / settings
extern HSTREAM currentStream;
extern DWORD   g_masterFreq;
extern DWORD   g_masterChans;
extern float   currentVolume;
extern bool    g_rememberVolume;
extern wchar_t g_discogsToken[128];
extern bool    g_shuffle;
extern int     g_repeatMode;
extern wchar_t g_iniPath[MAX_PATH];
extern int     g_rememberSession;
extern wchar_t g_mediaFolder[MAX_PATH];
extern std::vector<std::wstring> g_mediaFolders;
extern bool    g_mediaActive;
extern bool    g_pitchEnabled;
extern float   g_pitchSemitones;
extern bool    g_multiInst;
extern bool    g_dropAppend;
extern bool    g_dropLoadDir;
extern wchar_t g_outDeviceName[256];
extern bool    g_darkMode;
extern bool    g_modernStyle;
extern int     g_modernSize;
extern bool    g_favActive;
extern HFONT   g_fontUI;
extern HFONT   g_fontMono;
extern HFONT   g_fontBold;
extern HBRUSH  g_brBg;
extern HBRUSH  g_brList;
extern HBRUSH  g_brMenu;

// Gapless playback
extern HSTREAM g_decStream;
extern HSTREAM g_decNext;
extern int     g_decNextIdx;
extern volatile HSTREAM g_decOldToFree;
extern volatile LONG g_gaplessHalt;
extern volatile LONG g_seeking;

// DTS decode state
extern DcaDecoder* g_dcaDec;
extern double  g_dcaDuration;
extern int     g_dcaSampleRate;
extern int     g_dcaChannels;
extern volatile int64_t g_dcaFramesOut;
extern DcaDecoder* g_lastDcaDec;
extern DcaDecoder* g_dcaDecNext;

// Seek / volume UI state
extern bool    g_seekDragging;
extern double  g_seekDragPos;
extern bool    g_volDragging;
extern float   g_audioPeakHold;
extern ULONGLONG g_audioPeakTime;
extern bool    g_volPeaking;
extern float   g_peakLevel;
extern float   g_bassLevel;
extern float   g_peakHold;
extern bool    g_seekKeyHeld;
extern int     g_seekKeyDir;
extern int     g_seekRepeatCount;
extern float   g_seekStep;

// Subclass procs
extern WNDPROC g_OldListProc;
extern WNDPROC g_OldBtnProc;
extern WNDPROC g_OldStatusProc;
extern HWND    g_hoveredBtn;

// Playlist / browser
extern std::vector<Track> g_playlist;
extern std::vector<Track> g_savedPlaylist;
extern std::vector<int>   g_shuffleOrder;
extern std::vector<UndoRemove> g_undoRemove;
extern int g_currentIndex;
extern std::vector<MediaBrowserItem> g_browserItems;
extern bool   g_browserActive;
extern bool   g_browserReturn;
extern wchar_t g_browserPath[MAX_PATH];
extern wchar_t g_browserReturnPath[MAX_PATH];
extern int  g_ctxTrackIndex;
extern bool g_ctxIsBrowser;
extern wchar_t g_ctxFilePath[MAX_PATH];

// Listbox drag-reorder state
extern bool  g_lbDragging;
extern int   g_lbDragFrom;
extern int   g_lbDragCur;
extern bool  g_lbDragMoved;

// Windows
extern HWND   g_hwndSearch;
extern HWND   hSearchEdit;
extern HWND   hSearchList;
extern std::vector<int> g_searchResults;
extern HWND   g_hwndInfo;
extern HWND   g_hwndDiscogs;
extern HWND   g_hwndInfoParent;
extern HWND   g_hwndRadio;
extern HWND   g_hwndAssoc;
extern HWND   g_hwndOptions;
extern HWND   g_hwndHotkeyDlg;
extern bool   g_trayAdded;

// Taskbar / SMTC
extern ITaskbarList3* g_pTaskbar;
extern HICON  g_thumbIcons[2];
extern UINT   g_WM_TASKBARBUTTONCREATED;

// Status bar scroll state
extern int    g_stScrollX;
extern int    g_stNameW;
extern int    g_stNameAreaW;
extern bool   g_stScrolling;
extern int    g_stPause;
extern wchar_t g_stLastText[512];

// Column view state
extern bool g_colVisible[COL_COUNT];
extern int  g_colOrder[COL_COUNT];
extern int  g_colWidth[COL_COUNT];
extern int  g_sortCol;
extern bool g_sortAsc;
extern int  g_hdrHotItem;
extern std::vector<Track> g_unsortedPlaylist;

// Hotkeys
extern std::vector<SoundHotkey> g_soundHotkeys;
extern SoundHotkey g_fnHotkeys[FNHK_COUNT];
extern BYTE g_riDown[256];
extern BYTE g_riHkDown[256];
extern wchar_t s_hkBindPath[MAX_PATH];
extern int    s_hkBindFn;

// Mic output
extern bool    g_micOutEnabled;
extern std::vector<std::wstring> g_micTargets;
extern int     g_micOutDev;
extern std::vector<MicOutTap> g_micTaps;
extern HDSP    g_micTapDsp;
extern DWORD   g_micTapLastFlush;
extern std::vector<int> g_micInitedDevs;
extern bool    g_micOutMissingShown;
extern bool    g_micOutHintShown;
extern bool    g_micOutDevFailShown;
extern CRITICAL_SECTION g_micTapCs;

// Library (favorites + .bpp playlists)
extern wchar_t g_libDir[MAX_PATH];
extern wchar_t g_plDir[MAX_PATH];
extern wchar_t g_favDir[MAX_PATH];
extern HMENU   g_hLibMenu;
extern HMENU   g_hPlSubMenu;
extern std::vector<std::wstring> g_favorites;
extern std::vector<BppPlaylist> g_bppPlaylists;
extern std::vector<Track> g_libSavedPlaylist;
extern int g_libSavedIndex;
extern int g_libActivePlaylist;

// FLAC decode state
extern FlacDecoder*  g_flacDec;
extern FlacDecoder*  g_flacDecNext;
extern FlacDecoder*  g_lastFlacDec;
extern double        g_flacDuration;
extern int           g_flacSampleRate;
extern FLAC__uint64  g_flacSamplesOut;

// Artwork cache
extern BYTE*  g_artBytes;
extern DWORD  g_artSize;
extern wchar_t g_artExt[8];
extern HBITMAP g_thumbPlaceholder;
extern HBITMAP g_dcgPreviewBmp;

// Internet radio
extern bool g_radioPlaying;
extern HSTREAM g_radioStream;
extern wchar_t g_radioStationName[256];
extern wchar_t g_radioNowPlaying[512];
extern bool g_radioShowingFavs;
extern const int g_radioServerCount;
extern WNDPROC g_OldRadioEditProc;
extern WNDPROC g_OldSearchEditProc;
extern WNDPROC g_OldHdrProc;

// Options dialog
extern int   s_optPage;
extern HFONT s_optHintFont;

// ============================================================
//  Function declarations  (definitions in BillyPro.cpp)
// ============================================================
// --- Helpers ---
void FormatTime(double sec, wchar_t* out, size_t n);
const wchar_t* Filename(const wchar_t* p);
bool IsAudio(const wchar_t* p);

// --- Playlist / media browser ---
void ClearPlaylist();
bool PickFolder(HWND hwndOwner, const wchar_t* title, wchar_t* outPath, int maxLen);
bool IsMediaRoot(const wchar_t* dir);
void FillBrowser(const wchar_t* dirIn);
void BrowserNavigate(int idx);
int BrowserListboxIndex(int playlistIdx);
void SelectPlayingTrack(int idx);
void AddTrack(const wchar_t* path);
void LoadFolder(const wchar_t* folder);
void AddFolder(const wchar_t* folder);

// --- INI settings / session ---
void GetIniPath();
void SaveSettings();
void LoadSettings();
void GetSessionPath(wchar_t* out, size_t n);
void SaveSession();
bool RestoreSession();

// --- M3U ---
bool IsM3U(const wchar_t* p);
void LoadM3UFromPath(const wchar_t* path, bool append = false);

// --- Hotkeys ---
void HkEncodeKey(const wchar_t* path, wchar_t* out, size_t n);
void HkDecodeKey(const wchar_t* key, wchar_t* out, size_t n);
int FindSoundHotkey(const wchar_t* path);
const wchar_t* FNHK_KEY(int i);
const wchar_t* FNHK_NAME(int i);
int FNHK_BY_KEY(const wchar_t* key);
void LoadSoundHotkeys();
void WriteSoundHotkeyIni(const wchar_t* iniKey, const SoundHotkey* hk);
void RiClearKeyStates();
UINT RiVirtualKey(const RAWKEYBOARD& rb);
UINT RiBaseVk(UINT vk);
bool RiTypingCls(HWND h);
bool RiTypingFocus();
void RiHandleKeyboard(HWND hwnd, const RAWKEYBOARD& rb);
bool RegisterRawKeyboard(HWND hwnd);
void UnregisterRawKeyboard();
void TriggerSoundHotkey(int slot);
void FormatHotkeyText(UINT vk, UINT mods, wchar_t* out, size_t n);
int MatchLocalSoundHotkey(UINT vk, UINT mods);
int MatchLocalFnHotkey(UINT vk, UINT mods);
void PauseOnly();
void TriggerFnHotkey(int i);
bool IsTypingFocus();
LRESULT CALLBACK HotkeyDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void OpenHotkeyBindDialog(const wchar_t* path, int fnIdx);

// --- Mic output (soundboard) ---
wchar_t MicOutUp(wchar_t c);
bool MicOutContainsI(const wchar_t* hay, const wchar_t* needle);
bool MicOutNameMatches(const char* nameA);
int MicOutFindDeviceByName(const wchar_t* name);
int MicOutFindDevice();
bool MicOutIsInitedByUs(int idx);
bool MicOutEnsureDeviceByIndex(int idx);
void MicOutReleaseDevice();
void MicOutHintOnce();
int MicOutRouteBegin();
void MicOutRouteEnd(int prev);
void CALLBACK MicOutDevFailSync(HSYNC, DWORD, DWORD, void*);
void MicOutArmDevFailSync();
void CALLBACK MicTapDSP(HDSP, DWORD, void* buffer, DWORD length, void*);
void MicOutStopTap();
void MicOutMaybeAttachTap();
void MicOutPauseTap(bool pause);
void MicOutUpdateTapVolume();
void MicOutFlushTap(bool force);
void MicOutApplySettings(bool justEnabled);
void MicOutStartupResolve();
void MicOutShutdown();

// --- Library: favorites + playlists ---
void GetLibDir();
void LoadFavorites();
void SaveFavorites();
bool IsFavorite(const wchar_t* path);
void RefreshListboxStars();
void AddFavorite(const wchar_t* path);
void RemoveFavorite(const wchar_t* path);
void ScanPlaylists();
void LoadBppPlaylist(const wchar_t* path);
void AddTrackToPlaylist(const wchar_t* bppPath, const wchar_t* trackPath);
void ShowNewPlaylistDialog(HWND hwnd, const wchar_t* trackPath);
void LibRestorePlaylist();
void LibSaveIfNeeded();
void LibShowTracks(const std::vector<std::wstring>& paths);
void LoadFavoritesIntoPlaylist();
void LoadBppIntoPlaylist(int plIdx);

// --- Output device ---
void ApplyStoredOutDevice();

// --- Playback engine ---
void ApplyPitch();
void StopAudio();
DWORD CALLBACK GaplessProc(HSTREAM handle, void* buffer, DWORD length, void* user);
void CALLBACK EndSyncProc(HSYNC, DWORD, DWORD, void* user);
void UpdateVolume();
double GetPitchSpeedRatio();
void SeekToSeconds(double sec, bool userSeek = false);
double DcaGetPosition();
double GetTrackLength();
double GetPlayPos();
void UpdateTimeDisplays();
void UpdatePlayBtn();
void UpdateWindowTitle();
void PlayIndex(int idx);
void TogglePlayPause();
void PlayNext();
void PlayPrev();
int ComputeNextIndex();
void PreloadNext();

// --- DTS (dcadec) ---
bool IsDtsWav(const wchar_t* path);
bool DcaScanSync(FILE* fp, int64_t maxBytes);
size_t DcaReadFrame(DcaDecoder* d);
bool DcaDecodeFrame(DcaDecoder* d);
void DcaSeek(double sec);
void DcaFreeData(DcaDecoder* d);
DWORD CALLBACK DcaStreamProc(HSTREAM handle, void* buffer, DWORD length, void* user);
HSTREAM CreateDtsStream(const wchar_t* path);
void DcaActivate();

// --- FLAC (libFLAC) ---
FLAC__StreamDecoderWriteStatus FlacWriteCb(const FLAC__StreamDecoder*, const FLAC__Frame* frame,
    const FLAC__int32* const buffer[], void* client_data);
void FlacMetaCb(const FLAC__StreamDecoder*, const FLAC__StreamMetadata* metadata, void* client_data);
void FlacErrorCb(const FLAC__StreamDecoder*, FLAC__StreamDecoderErrorStatus, void*);
void FlacFreeData(FlacDecoder* d);
DWORD CALLBACK FlacStreamProc(HSTREAM handle, void* buffer, DWORD length, void* user);
bool IsFlacFile(const wchar_t* path);
HSTREAM CreateFlacStream(const wchar_t* path);
double FlacGetPosition();
void FlacActivate();

// --- Tray ---
void AddTrayIcon(HWND hwnd);
void RemoveTrayIcon();
void UpdateTrayTooltip();
void ShowTrayContextMenu(HWND hwnd);

// --- Status bar ---
void UpdateStatusBar();

// --- Seek / volume custom controls ---
double GetPlaybackFrac();
double FracFromX(HWND hwnd, int x);
void PaintSeekBar(HWND hwnd);
LRESULT CALLBACK SeekBarProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void PaintVolBar(HWND hwnd);
void VolumeFromY(HWND hwnd, int y);
LRESULT CALLBACK VolBarProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

// --- Buttons / listbox ---
void DrawBtn(DRAWITEMSTRUCT* dis, BtnType type);
LRESULT CALLBACK BtnHotProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
int LBHitTest(HWND hwnd, int y);
void ReorderTrack(int srcIdx, int destIdx);
LRESULT CALLBACK ListBoxProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void ShowTrackContextMenu(HWND hwnd, int trackIdx, POINT pt);

// --- Artwork / thumbnails ---
HBITMAP LoadEmbeddedArtworkSized(HSTREAM stream, int size);
void ClearThumbCache();
HBITMAP CreatePlaceholderBitmap();
HBITMAP DecodeImageToThumb(const BYTE* imgData, DWORD imgSize, int size);
HBITMAP LoadThumbFromID3v2(FILE* f, int size);
HBITMAP LoadThumbFromFLAC(FILE* f, int size);
HBITMAP LoadThumbFromWAV(FILE* f, int size);
HBITMAP LoadThumbFromFile(const wchar_t* path, int size);
HBITMAP GetThumbForPath(const wchar_t* path);
void RecreateListbox();
void ToggleModernStyle();

// --- Tag writing ---
void BuildID3v2TextFrames(std::vector<BYTE>& frames,
    const wchar_t* title, const wchar_t* artist, const wchar_t* album,
    const wchar_t* year, const wchar_t* track, const wchar_t* genre);
std::vector<BYTE> ExtractAPICFrame(const BYTE* tagData, DWORD tagSize, BYTE ver);
bool WriteID3v2ToMP3(const wchar_t* path,
    const wchar_t* title, const wchar_t* artist, const wchar_t* album,
    const wchar_t* year,  const wchar_t* track,  const wchar_t* genre);
bool WriteTagsToFLAC(const wchar_t* path,
    const wchar_t* title, const wchar_t* artist, const wchar_t* album,
    const wchar_t* year, const wchar_t* track, const wchar_t* genre);
bool WriteID3v2ToWAV(const wchar_t* path,
    const wchar_t* title, const wchar_t* artist, const wchar_t* album,
    const wchar_t* year, const wchar_t* track, const wchar_t* genre);

// --- HTTP / Discogs ---
std::string UrlEncode(const wchar_t* wide);
std::wstring JsonGet(const char* json, const char* key);
std::string DiscogsHttpGet(const wchar_t* url, int timeoutSec = 8);
std::vector<BYTE> HttpGetBinary(const wchar_t* url, int timeoutSec = 10);
std::vector<BYTE> BuildAPICFrame(const BYTE* imgData, DWORD imgSize);
bool IsVinylSide(const wchar_t* s, int len);
void ParseFilename(const wchar_t* filename, wchar_t* artist, int aLen, wchar_t* title, int tLen);
void DiscogsSearch(const wchar_t* artist, const wchar_t* title, HWND hStatus);
void DiscogsFetchRelease(int releaseId, DiscogsResult* out);
std::vector<std::wstring> DiscogsFetchTracklist(int releaseId);
void DiscogsFillAllTracks(int releaseId, DiscogsResult* release, HWND hStatus);
LRESULT CALLBACK DiscogsWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void OpenDiscogsDialog(HWND hwndInfoParent, const wchar_t* filename);

// --- Internet radio ---
void GetRadioFavPath(wchar_t* out, int maxLen);
void LoadRadioFavs();
void SaveRadioFavs();
bool IsRadioFav(const wchar_t* url);
std::string RadioHttpGet(const wchar_t* path);
void RadioSearch(const wchar_t* query, const wchar_t* genre, HWND hStatus);
void RadioRegisterClick(const wchar_t* uuid);
void RadioPlayStation(int idx);
LRESULT CALLBACK RadioEditSubProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK RadioWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void OpenRadioDialog();

// --- Audio info dialog ---
LRESULT CALLBACK InfoWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void OpenAudioInfoForData(AudioInfoData& d);
void OpenAudioInfoDialog(int trackIdx);
void OpenAudioInfoForPath(const wchar_t* path);

// --- File associations ---
void RegisterFileAssoc(const wchar_t* ext);
void UnregisterFileAssoc(const wchar_t* ext);
bool IsExtAssociated(const wchar_t* ext);
LRESULT CALLBACK AssocDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void OpenFileAssocDialog();

// --- Taskbar thumb buttons / SMTC ---
HICON CreateThumbIcon(const wchar_t* symbol);
void UpdateThumbButtons();
void SmtcInit(HWND hwnd);
void SmtcUpdatePlaybackStatus();
void SmtcUpdateMetadata();
void SmtcCleanup();

// --- Options dialog ---
LRESULT CALLBACK OptChildWheelProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp,
                                   UINT_PTR, DWORD_PTR);
LRESULT CALLBACK OptPanelProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);
void OptSwitchPage(int page);
void OptMicAreaEnable(HWND hwnd);
LRESULT CALLBACK OptionsDlgProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void OpenOptionsDialog();

// --- Search ---
void SearchFilter();
void SearchPlaySelected();
LRESULT CALLBACK SearchEditSubProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void SearchDeleteSelected();
LRESULT CALLBACK SearchWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
void OpenSearchDialog();

// --- Theme / fonts ---
void ApplyTheme();
void CreateFonts();

// --- Column view ---
// Tag cache for column view (artist/title/album... + quick duration)
struct TagCache {
    std::wstring artist, title, album, genre, year, track;
    int bitrate; int sampleRate; int channels;
    bool loaded;
};
extern std::map<std::wstring, TagCache> g_tagCache;
TagCache& GetTagsForFile(const wchar_t* path);
double QuickFileDuration(const wchar_t* path);
void SyncColumnView();
void SaveColumnOrderFromHeader();
void RebuildColumnHeader();
int GetColumnRects(RECT listRc, RECT* colRects, int* colIDs, int maxCols);
void GetColumnText(int colId, int trackIdx, const wchar_t* trackPath,
    const wchar_t* displayText, wchar_t* out, int maxLen);
void AutoFitColumn(int headerIdx);
void ShowColumnPickerMenu(HWND hwnd, POINT pt);
void RebuildListboxAfterSort(const wchar_t* curPath);
void SortPlaylistByColumn(int colId, bool ascending);
void RestoreUnsortedPlaylist();
LRESULT CALLBACK HdrSubProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);
void CreateColumnHeader(HWND hwnd);
void ToggleColumnView();

// --- Layout / window plumbing ---
void LayoutControls(HWND hwnd);
void HandleDrop(HDROP hd);
void RegisterCustomClasses(HINSTANCE hInst);
bool HandleGlobalKey(WPARAM vk);
LRESULT CALLBACK StatusBarProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);
void MenuInitOwnerDraw(HMENU hm);
void MenuFreeOwnerDrawStrings(HMENU hm);
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
