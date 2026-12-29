// Nightfall: top bar, window tiler, launcher, wallpaper picker and live wallpaper in one small program.
#pragma once
#define UNICODE
#define _UNICODE
#define NOMINMAX
#define _WIN32_WINNT 0x0A00
#include <windows.h>
#include <windowsx.h>
#include <objbase.h>
#include <shlobj.h>
#include <shellapi.h>
#include <dwmapi.h>
#include <d2d1.h>
#include <dwrite_3.h>
#include <wincodec.h>
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <mutex>
#include <thread>
#include <atomic>
#include <algorithm>
#include <cmath>
#include <memory>
typedef std::wstring S;
typedef uint32_t Col;                       // 0xAARRGGBB
template<class T> struct P {                // tiny COM pointer
  T* p=nullptr; P(){} P(const P&o):p(o.p){if(p)p->AddRef();} ~P(){reset();}
  P& operator=(const P&o){ if(o.p)o.p->AddRef(); reset(); p=o.p; return *this; }
  void reset(){ if(p){T*q=p;p=nullptr;q->Release();} }
  T* operator->()const{return p;} operator T*()const{return p;} T** operator&(){reset();return &p;} void** v(){reset();return (void**)&p;}
};
struct R { float x=0,y=0,w=0,h=0; bool in(float a,float b)const{return a>=x&&a<x+w&&b>=y&&b<y+h;} };
namespace C { extern Col base,mantle,crust,s0,s1,s2,o0,o2,sub0,sub1,text,mauve,blue,sky,sapphire,green,yellow,peach,red,maroon; const Col white=0xffffffff; }
struct Pix; struct Theme { const wchar_t*name; Col c[20]; }; extern const Theme kThemes[]; extern const int kThemeN; void themeLoad(); int themeIndex(); const Theme& themeAt(int i); bool themeFade(HWND h); bool themeStep(HWND h); extern const wchar_t*kMatch; extern float gVeil; Col veil(Col c); void paletteFrom(const Pix&x,Col o[20]); double contrastOf(Col a,Col b); void paletteAsk(); bool paletteFresh(); int helperPalette(); HBITMAP picCover(const S&p,int w,int h); S weVideo(const S&p); void wallOutside(); extern const wchar_t*kAccents[8]; Col accentOf(const Theme&t,int a);
inline Col A(Col c,float a){ return (c&0xffffff)|((Col)(std::min(1.f,std::max(0.f,a))*((c>>24)&255)+.5f)<<24); }

// ---- app-wide
enum { WM_TICK=WM_APP+1, WM_TRAYCHG, WM_MEDIA, WM_WEATHER, WM_AUDIO, WM_THUMB, WM_APPS, WM_FILES, WM_WMEVT, WM_QUITALL, WM_UI, WM_BRIGHT };
extern HWND gMain; extern HINSTANCE gInst; extern float gS; extern S gDir; extern RECT gMon; extern bool gShot;
void logf(const wchar_t*f,...);
S cfg(const wchar_t*sec,const wchar_t*key,const wchar_t*def); void cfgSet(const wchar_t*sec,const wchar_t*key,const S&v);
void ui(std::function<void()> f);           // run on the main thread
S low(S s); S fmt(const wchar_t*f,...); S procName(HWND h); S exePath(HWND h); void run(const S&file,const S&args=L""); 
void refreshMon(); bool isFullscreen(HWND h);

// ---- drawing (all sizes in 96-dpi units)
enum Font { Main, Mono, Icons, Ui };
struct G { ID2D1DCRenderTarget*t; float w,h;
  void fill(R r,Col c,float rad=0); void stroke(R r,Col c,float width=1,float rad=0); void line(float x1,float y1,float x2,float y2,Col c,float w=1,bool dot=false);
  void grad(R r,Col top,Col mid,Col bot,float y0,float y1); void ring(float cx,float cy,float d,float th,float frac,Col c,Col bg); void circle(float cx,float cy,float r,Col c);
  void text(const S&s,R r,Font f,float size,Col c,int align=0,int weight=500,bool wrap=false); void poly(const std::vector<D2D1_POINT_2F>&p,Col fill,Col strokeC,float sw,bool closed=true);
  void bmp(ID2D1Bitmap*b,R r,float op=1); void folder(R r,Col c,const wchar_t*emblem=0); void clipPush(R r); void clipPop(); void skewCard(ID2D1Bitmap*b,float cx,float cy,float w,float h,float lean,float op,Col border,float bw,Col dim);
};
float textW(const S&s,Font f,float size,int weight=500);
bool gfxInit(); ID2D1DCRenderTarget* gfxTarget();
P<ID2D1Bitmap> bmpFromPixels(const void*bgra,int w,int h); P<ID2D1Bitmap> bmpFromIcon(HICON ic); extern P<IWICImagingFactory> gWic;
struct Pix { int w=0,h=0; std::vector<uint32_t> d; }; bool pixFromHbitmap(HBITMAP b,Pix&o); bool shellThumb(const S&path,int w,int h,bool iconOnly,Pix&o);
struct Surf { HWND h=0; int w=0,ht=0; HDC dc=0; HBITMAP bm=0; void*bits=0; HGDIOBJ old=0; BYTE alpha=255;
  void size(int w,int h); void drop(); void draw(std::function<void(G&)> f); void drawPart(RECT px,std::function<void(G&)> f); void pushPart(RECT px); void push(int x,int y); void push(); void save(const S&file); ~Surf(); };
HWND makeLayered(const wchar_t*cls,WNDPROC p,DWORD ex); void blur(HWND h,bool on);

// ---- popups
struct Hit { R r; std::function<void(int)> click; std::function<void(float)> drag; std::function<void(int)> wheel; };
struct Popup { Surf s; float w=300,h=200; int ax=0; std::function<void(G&,Popup&)> draw; std::vector<Hit> hits; float mx=-1,my=-1; int dragI=-1; int id=0; DWORD closed=0;
  void toggle(int id,float w,float h,int anchorX,std::function<void(G&,Popup&)> d); void resize(float w,float h); void close(); void redraw(); bool open(){return id!=0;} bool hot(R r){return r.in(mx,my);} void hit(R r,std::function<void(int)> f){hits.push_back({r,f,nullptr,nullptr});} };
extern Popup gPop; void popInit(); void menuFrame(G&g);
void popCalendar(int x); void popCpu(int x); void popMem(int x); void popWeather(int x); void popMedia(int x); void popControl(int x); void popTray(int x); void popMenu(int x); void popUpdate(int x); void popView(int x); void panelClose();

// ---- services
struct Stats { float cpu=0,mem=0; std::vector<float> hc,hm,hg; std::atomic<int> gpu{-1},gTemp{-1}; std::atomic<unsigned long long> gUsed{0},gTotal{0}; S gName; MEMORYSTATUSEX ms{}; float viz[12]={}; bool vizOn=false; }; extern Stats gStats; void statsTick(int n);
struct Media { bool has=false,playing=false; S title,artist,source; }; extern Media gMedia; extern std::mutex gMx; void mediaCmd(int c); // 0 toggle 1 next 2 prev
struct Hour { int h; float t; int code; bool day; }; struct Day { S name; float lo,hi; int code; };
struct Weather { bool ok=false,f=false; int off=0; float t=0,feels=0,wind=0; int hum=0,code=0; bool day=true; std::vector<Hour> hrs; std::vector<Day> days; }; extern Weather gWx; S wxIcon(int code,bool day); S wxText(int code);
void servicesStart(); void servicesStop();
float volGet(bool mic); void volSet(bool mic,float v); bool muteGet(bool mic); void muteSet(bool mic,bool m); extern std::atomic<int> gBright; void brightSet(int v);
bool dndGet(); void dndSet(bool on); bool darkGet(); void darkSet(bool on); S planName(); void planNext();

// ---- bar, tray, tiler, launcher, wallpaper
void barInit(); void barDraw(); void barViz(); void barApps(); void barFlash(HWND h,bool on); void barStop(); void barReassert(); int barH(); void barShow(bool on);
struct TrayIcon { HWND h; UINT id,cb,ver; GUID guid; bool hasGuid,hidden; S tip; HICON ic; uint32_t h0=0,h1=0; }; extern std::vector<TrayIcon> gTray; void trayInit(); void trayStop(); void trayClick(TrayIcon t,int btn); void taskbarHide(bool hide);
S appLabel(HWND h); bool taskWindow(HWND h);
struct WsInfo { int n; bool active,used; }; void wmInit(); void wmStop(); void wmEvent(DWORD ev,HWND h); bool wmHotkey(int id); std::vector<WsInfo> wmList(); void wmGo(int n); void wmToggleDir(); int wmView(); void wmSetView(int v); bool wmHoriz(); void wmActivate(HWND h); bool wmSeen(HWND h); bool wmFront(HWND h); void wmMinimize(HWND h); void wmClose(HWND h); void wmRelayout(); bool wmShows(HWND h); void wmPauseToggle(); void openTerminal();
void launcherInit(); void launcherToggle(); void launcherMsg(UINT m,WPARAM w,LPARAM l); void launcherShot(const S&dir); void launcherStop();
void wallInit(); void wallPicker(); void wallSet(const S&path,bool animate); void wallStop(bool toNormal); void wallTick(); bool isVideo(const S&p); void wallShot(const S&dir); S wallFolder(); void wallReassert();
// ---- app windows (Files, Settings): custom header, frosted background
struct Edit { S t; size_t car=0,sel=0; bool all=false; void set(const S&s,bool selAll); bool key(WPARAM k); bool ch(wchar_t c); void draw(G&g,R r,float size,bool focus,const S&hint); };
struct HitB { R r; std::function<void()> f; std::function<void(float)> drag; std::function<void()> alt; };
struct Frame { HWND h=0; Surf s; float mx=-1,my=-1; int drag=-1; std::vector<HitB> hits; std::function<void(G&)> paint; std::function<LRESULT(UINT,WPARAM,LPARAM,bool&)> msg; float headH=48; bool inPaint=false;
  bool create(const wchar_t*cls,const wchar_t*title,int w,int ht); void redraw(); bool hot(R r){return r.in(mx,my);} void hit(R r,std::function<void()> f){hits.push_back({r,f,nullptr,nullptr});} void slider(R r,std::function<void(float)> f){hits.push_back({r,nullptr,f,nullptr});} void winButtons(G&g); void button(G&g,R r,const wchar_t*ic,std::function<void()> f,bool on=false,float sz=15); };
int filesMain(const S&path,bool select=false); int settingsMain(const S&page); void openFiles(const S&p,bool select=false); void explorerAllow(); void explorerFront(HWND h); void explorerCatch(HWND h); void explorerInit(); bool wmCloak(HWND h,bool c); void showDesktop(); void wmTick(); typedef std::function<LRESULT(UINT,WPARAM,LPARAM)> MenuMsg; int themedMenu(HMENU m,POINT screen,bool right=false,MenuMsg shell=nullptr,std::function<const wchar_t*(int)> icon=nullptr); bool wallIsStill(); void wallStill(bool on); void wallStillApply(); int wallVol(); void wallVolSet(int v); void wallVolInit(); bool engineVolume(int v); bool isEngine(const S&p); void wallVolApply(); void liveSound(const S&path,std::atomic<LONGLONG>&vp,std::atomic<bool>&stop,std::atomic<bool>&pause); int helperMeasure(int secs,bool show); S exeLabel(S n); ID2D1Bitmap* exeIcon(const S&path); void popApps(int x); struct AppVol{ S path,name; float v=0; bool mute=false,sys=false; }; std::vector<AppVol> appVols(); void appVolSet(const S&path,float v,int mute); void appVolDrop(); void deskInit(); void deskStop(); void deskPlace(); int deskHelper(const S&what,const S&arg); void wallNext(); bool isWe(const S&p); bool isLive(const S&p); S wallName(const S&p); S wePicture(const S&p); S weFind(const S&p); bool taskbarOn(); void taskbarSet(bool on); void popGpu(int x); void openSettingsUi(const S&page); void filesDefault(bool on); bool filesIsDefault(); bool terminalApply(); void wmReload(); void broadcastReload(); extern UINT gReload; void filesShot(const S&d); void settingsShot(const S&d);
struct Found { S loc,name; ULONGLONG size=0; FILETIME mt{}; DWORD attr=0; int rank=0; }; void searchStart(const S&cur,bool all); int searchQuery(const S&text,const S&cur,std::function<void(int,std::vector<Found>*,int,bool)> cb); void searchStop(); void searchDrop();
bool isPic(const S&p); std::vector<S> wallList(); void wallApply(const S&p); void terminalRestore();
// ---- safety, backups, clipboard, resting
int tasksMain(const S&page); void openTasks(); bool tasksOn(); void tasksKey(bool on); void tasksKeyAgain(); void gpuWatch(); extern std::atomic<bool> gRest; void guardStart(); int guardMain(DWORD pid); S prevExe(); S nfHome(); void swapFinish(); bool sameFile(const S&a,const S&b); std::vector<S> backups(); S backupLabel(const S&f); void backupAuto(); void settingsHeal(); bool backupSave(const S&to); bool backupRestore(const S&f);
extern std::vector<S> gClips; bool clipOn(); void clipAdd(const S&t); void clipChanged(); void launcherClips(); void wmRecover(); void desktopIcons(bool hide); void wallRest(bool on); void barSecond(); bool unitCalc(const S&q,S&out);
struct Busy { Busy(); ~Busy(); }; typedef std::shared_ptr<Busy> Work; inline Work work(){ return std::make_shared<Busy>(); } bool copyWindow(DWORD pid); // work under way that must finish before a window's program ends
extern bool gLiveOn; extern HWND gPrev; void keepFocus(); void giveFocus();
// ---- helpers: this same exe, run briefly for heavy work so its memory is returned afterwards
struct Editor { S name,exe; }; std::vector<Editor> editorsFound(); bool editorNow(Editor&e); int winBuild(); float monScale(HMONITOR m); int battery(bool&plugged); bool wxImperial(); void cityFirst(); void cityLoad(); void cityOffset(int s); void cityTime(SYSTEMTIME&t,bool always=false); int helperPlace(const S&what); extern const wchar_t*kVer; int helperUpdate(); void updateTick(int n); S updateNew(); bool updateOn(); bool winPics(const S&p); void weatherPoke(); void termFont(); void termFontRemove(); void terminalReady(); void terminalConsole(); HANDLE helper(const S&args); void helperIndex(); int helperWeather(const S&url); int helperThumbs(); int helperReveal(const S&p,bool anim); int helperLive(const S&p); S thumbFile(const S&p); extern HANDLE gJob;
