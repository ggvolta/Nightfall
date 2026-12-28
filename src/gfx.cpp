#include "base.h"
static P<ID2D1Factory> d2; static P<ID2D1DCRenderTarget> rt; static P<IDWriteFactory5> dw; static P<IDWriteFontCollection1> fonts; P<IWICImagingFactory> gWic; static bool wic(){ if(!gWic)CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_IWICImagingFactory,gWic.v()); return gWic; }
static P<ID2D1StrokeStyle> dots;
static D2D1_COLOR_F cf(Col c){ return D2D1::ColorF(((c>>16)&255)/255.f,((c>>8)&255)/255.f,(c&255)/255.f,(c>>24)/255.f); }
static P<ID2D1SolidColorBrush> br; static ID2D1Brush* B(Col c){ if(!br) rt->CreateSolidColorBrush(cf(c),&br); else br->SetColor(cf(c)); return br; }
ID2D1DCRenderTarget* gfxTarget(){ return rt; }
static bool mdl2=false; static S icon10(S s){ static const wchar_t m[][2]={{0xe622,0xe892},{0xe623,0xe893},{0xe62e,0xe769},{0xf5b0,0xe768},{0xf285,0xe708},{0xf12e,0xe720}}; for(auto&c:s)for(auto&q:m)if(c==q[0])c=q[1]; return s; } // Windows 10 has the older icon font
static void addFont(IDWriteInMemoryFontFileLoader*ld,IDWriteFontSetBuilder1*sb,int id){ HRSRC r=FindResource(gInst,MAKEINTRESOURCE(id),RT_RCDATA); if(!r)return; void*p=LockResource(LoadResource(gInst,r)); P<IDWriteFontFile> f;
  if(SUCCEEDED(ld->CreateInMemoryFontFileReference(dw,p,SizeofResource(gInst,r),nullptr,&f))) sb->AddFontFile(f); }
bool gfxInit(){
  if(FAILED(D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED,&d2))) return false;
  if(FAILED(DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED,__uuidof(IDWriteFactory5),(IUnknown**)&dw))) return false;
  auto pr=D2D1::RenderTargetProperties(D2D1_RENDER_TARGET_TYPE_SOFTWARE,D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED),96,96);
  if(FAILED(d2->CreateDCRenderTarget(&pr,&rt))) return false; rt->SetTextAntialiasMode(D2D1_TEXT_ANTIALIAS_MODE_GRAYSCALE);
  auto sp=D2D1::StrokeStyleProperties(); sp.dashStyle=D2D1_DASH_STYLE_DOT; d2->CreateStrokeStyle(sp,nullptr,0,&dots);
  static P<IDWriteInMemoryFontFileLoader> ld; P<IDWriteFontSetBuilder1> sb; P<IDWriteFontSet> fs;
  if(SUCCEEDED(dw->CreateInMemoryFontFileLoader(&ld))){ dw->RegisterFontFileLoader(ld); if(SUCCEEDED(dw->CreateFontSetBuilder(&sb))){ for(int i=101;i<=103;i++) addFont(ld,sb,i); if(SUCCEEDED(sb->CreateFontSet(&fs))) dw->CreateFontCollectionFromFontSet(fs,&fonts); } }
  { P<IDWriteFontCollection> sc; UINT32 ix; BOOL ex=FALSE; if(SUCCEEDED(((IDWriteFactory*)dw)->GetSystemFontCollection(&sc,FALSE))&&sc)sc->FindFamilyName(L"Segoe Fluent Icons",&ix,&ex); mdl2=!ex; }
  return true; }
static IDWriteTextFormat* tf(Font f,float size,int weight){ static std::map<int,P<IDWriteTextFormat>> m; int k=(int)f*10000000+(int)(size*10)*1000+weight; auto&e=m[k];
  if(!e){ const wchar_t*n=f==Main?L"NF Main":f==Mono?L"NF Launcher":f==Icons?(mdl2?L"Segoe MDL2 Assets":L"Segoe Fluent Icons"):L"Segoe UI"; bool own=(f==Main||f==Mono)&&fonts;
    dw->CreateTextFormat(own?n:f==Main?L"Consolas":n,own?(IDWriteFontCollection*)fonts:nullptr,(DWRITE_FONT_WEIGHT)weight,DWRITE_FONT_STYLE_NORMAL,DWRITE_FONT_STRETCH_NORMAL,size,L"en-us",&e);
    if(e){ e->SetWordWrapping(DWRITE_WORD_WRAPPING_NO_WRAP); e->SetParagraphAlignment(DWRITE_PARAGRAPH_ALIGNMENT_CENTER); DWRITE_TRIMMING t={DWRITE_TRIMMING_GRANULARITY_CHARACTER,0,0}; P<IDWriteInlineObject> el; dw->CreateEllipsisTrimmingSign(e,&el); e->SetTrimming(&t,el);} }
  return e; }
static void snap(IDWriteTextLayout*,Font,float,size_t);
float textW(const S&s,Font f,float size,int weight){ P<IDWriteTextLayout> l; auto*t=tf(f,size,weight); if(!t||FAILED(dw->CreateTextLayout(s.c_str(),(UINT32)s.size(),t,4000,100,&l)))return 0; snap(l,f,size,s.size()); DWRITE_TEXT_METRICS m; l->GetMetrics(&m); return m.widthIncludingTrailingWhitespace; }
static void snap(IDWriteTextLayout*l,Font f,float size,size_t n){ if(f!=Main||size>14||gS!=1)return; P<IDWriteTextLayout1> a; float k=roundf(size*.6f)-size*.6f; if(SUCCEEDED(l->QueryInterface(__uuidof(IDWriteTextLayout1),a.v())))a->SetCharacterSpacing(0,k,0,{0,(UINT32)n}); } // whole-pixel letters, like the original bar
static D2D1_RECT_F q(R r){ return D2D1::RectF(r.x,r.y,r.x+r.w,r.y+r.h); }
void G::fill(R r,Col c,float rad){ if(rad>0) t->FillRoundedRectangle(D2D1::RoundedRect(q(r),rad,rad),B(c)); else t->FillRectangle(q(r),B(c)); }
void G::stroke(R r,Col c,float w,float rad){ R a{r.x+w/2,r.y+w/2,r.w-w,r.h-w}; if(rad>0) t->DrawRoundedRectangle(D2D1::RoundedRect(q(a),rad,rad),B(c),w); else t->DrawRectangle(q(a),B(c),w); }
void G::line(float x1,float y1,float x2,float y2,Col c,float w,bool dot){ t->DrawLine({x1,y1},{x2,y2},B(c),w,dot?(ID2D1StrokeStyle*)dots:nullptr); }
void G::circle(float x,float y,float r,Col c){ t->FillEllipse(D2D1::Ellipse({x,y},r,r),B(c)); }
void G::grad(R r,Col top,Col mid,Col bot,float y0,float y1){ D2D1_GRADIENT_STOP s[3]={{0,cf(top)},{.5f,cf(mid)},{1,cf(bot)}}; P<ID2D1GradientStopCollection> sc; P<ID2D1LinearGradientBrush> b; t->CreateGradientStopCollection(s,3,&sc); if(!sc)return;
  t->CreateLinearGradientBrush(D2D1::LinearGradientBrushProperties({0,y0},{0,y1}),sc,&b); if(b) t->FillRectangle(q(r),b); }
void G::ring(float cx,float cy,float d,float th,float fr,Col c,Col bg){ float r=(d-th)/2; t->DrawEllipse(D2D1::Ellipse({cx,cy},r,r),B(bg),th); fr=std::min(fr,.9999f); if(fr<=0.002f)return;
  std::vector<D2D1_POINT_2F> p; int n=std::max(3,(int)(fr*48)); for(int i=0;i<=n;i++){ float a=fr*6.2831853f*i/n; p.push_back({cx+r*sinf(a),cy-r*cosf(a)}); } poly(p,0,c,th,false); }
void G::poly(const std::vector<D2D1_POINT_2F>&p,Col f,Col sc,float sw,bool closed){ if(p.size()<2)return; P<ID2D1PathGeometry> g; P<ID2D1GeometrySink> k; d2->CreatePathGeometry(&g); g->Open(&k); k->BeginFigure(p[0],closed?D2D1_FIGURE_BEGIN_FILLED:D2D1_FIGURE_BEGIN_HOLLOW);
  k->AddLines(p.data()+1,(UINT32)p.size()-1); k->EndFigure(closed?D2D1_FIGURE_END_CLOSED:D2D1_FIGURE_END_OPEN); k->Close(); if(closed&&(f>>24)) t->FillGeometry(g,B(f)); if(sw>0) t->DrawGeometry(g,B(sc),sw); }
void G::text(const S&raw,R r,Font f,float size,Col c,int al,int weight,bool wrap){ const S old=f==Icons&&mdl2?icon10(raw):S(); const S&s=f==Icons&&mdl2?old:raw; auto*x=tf(f,size,weight); if(!x||s.empty())return; P<IDWriteTextLayout> l; if(FAILED(dw->CreateTextLayout(s.c_str(),(UINT32)s.size(),x,std::max(1.f,r.w),std::max(1.f,r.h),&l)))return;
  snap(l,f,size,s.size()); l->SetTextAlignment(al==1?DWRITE_TEXT_ALIGNMENT_CENTER:al==2?DWRITE_TEXT_ALIGNMENT_TRAILING:DWRITE_TEXT_ALIGNMENT_LEADING); if(wrap)l->SetWordWrapping(DWRITE_WORD_WRAPPING_WRAP); t->DrawTextLayout({r.x,r.y},l,B(c)); }
void G::bmp(ID2D1Bitmap*b,R r,float op){ if(b) t->DrawBitmap(b,q(r),op,D2D1_BITMAP_INTERPOLATION_MODE_LINEAR); }
void G::clipPush(R r){ t->PushAxisAlignedClip(q(r),D2D1_ANTIALIAS_MODE_PER_PRIMITIVE); } void G::clipPop(){ t->PopAxisAlignedClip(); }
void G::skewCard(ID2D1Bitmap*b,float cx,float cy,float cw,float ch,float lean,float op,Col bc,float bw,Col dim){
  float hh=ch/2-bw/2,hw=cw/2-bw/2,k=lean*hh; std::vector<D2D1_POINT_2F> p={{cx-hw+k,cy-hh},{cx+hw+k,cy-hh},{cx+hw-k,cy+hh},{cx-hw-k,cy+hh}};
  P<ID2D1PathGeometry> g; P<ID2D1GeometrySink> s; d2->CreatePathGeometry(&g); g->Open(&s); s->BeginFigure(p[0],D2D1_FIGURE_BEGIN_FILLED); s->AddLines(p.data()+1,3); s->EndFigure(D2D1_FIGURE_END_CLOSED); s->Close();
  if(b){ P<ID2D1BitmapBrush> bb; D2D1_SIZE_F z=b->GetSize(); float sc=std::max((cw+2*k)/z.width,ch/z.height); auto m=D2D1::Matrix3x2F::Scale(sc,sc)*D2D1::Matrix3x2F::Translation(cx-z.width*sc/2,cy-z.height*sc/2);
    t->CreateBitmapBrush(b,D2D1::BitmapBrushProperties(D2D1_EXTEND_MODE_CLAMP,D2D1_EXTEND_MODE_CLAMP,D2D1_BITMAP_INTERPOLATION_MODE_LINEAR),D2D1::BrushProperties(op,m),&bb); if(bb)t->FillGeometry(g,bb); } else t->FillGeometry(g,B(C::mantle));
  if(dim>>24) t->FillGeometry(g,B(dim)); if(bw>0&&(bc>>24)) t->DrawGeometry(g,B(bc),bw); }
P<ID2D1Bitmap> bmpFromPixels(const void*d,int w,int h){ P<ID2D1Bitmap> b; if(rt&&w>0&&h>0) rt->CreateBitmap(D2D1::SizeU(w,h),d,w*4,D2D1::BitmapProperties(D2D1::PixelFormat(DXGI_FORMAT_B8G8R8A8_UNORM,D2D1_ALPHA_MODE_PREMULTIPLIED)),&b); return b; }
P<ID2D1Bitmap> bmpFromIcon(HICON ic){ P<ID2D1Bitmap> b; ICONINFO ii; BITMAP m; if(!ic||!GetIconInfo(ic,&ii))return b; int z=32; if(ii.hbmColor&&GetObject(ii.hbmColor,sizeof m,&m))z=std::min(64,std::max(16,(int)m.bmWidth)); if(ii.hbmColor)DeleteObject(ii.hbmColor); DeleteObject(ii.hbmMask); Surf s; s.size(z,z); memset(s.bits,0,z*z*4); DrawIconEx(s.dc,0,0,ic,z,z,0,0,DI_NORMAL); GdiFlush(); auto*p=(uint32_t*)s.bits; bool a=false; for(int i=0;i<z*z;i++)if(p[i]>>24)a=true; for(int i=0;i<z*z;i++){ if(!a){if(p[i])p[i]|=0xff000000;} } return bmpFromPixels(p,z,z); }
bool pixFromHbitmap(HBITMAP h,Pix&o){ BITMAP b; if(!GetObject(h,sizeof b,&b)||b.bmWidth<=0)return false; o.w=b.bmWidth;o.h=abs(b.bmHeight);o.d.resize((size_t)o.w*o.h); BITMAPINFO i{}; i.bmiHeader={sizeof(BITMAPINFOHEADER),o.w,-o.h,1,32,BI_RGB};
  HDC dc=GetDC(0); int n=GetDIBits(dc,h,0,o.h,o.d.data(),&i,DIB_RGB_COLORS); ReleaseDC(0,dc); bool a=false; for(auto v:o.d) if(v>>24){a=true;break;} if(!a) for(auto&v:o.d)v|=0xff000000; return n>0; }
bool shellThumb(const S&path,int w,int h,bool icon,Pix&o){ P<IShellItemImageFactory> f; if(FAILED(SHCreateItemFromParsingName(path.c_str(),nullptr,IID_IShellItemImageFactory,f.v())))return false; HBITMAP b=0; SIZE z={w,h};
  if(FAILED(f->GetImage(z,icon?SIIGBF_ICONONLY|SIIGBF_BIGGERSIZEOK:SIIGBF_BIGGERSIZEOK|SIIGBF_THUMBNAILONLY,&b))&&FAILED(f->GetImage(z,SIIGBF_BIGGERSIZEOK,&b)))return false; bool r=pixFromHbitmap(b,o); DeleteObject(b); return r; }
void Surf::size(int nw,int nh){ if(nw==w&&nh==ht&&bm)return; if(!dc)dc=CreateCompatibleDC(0); if(bm){SelectObject(dc,old);DeleteObject(bm);} w=std::max(1,nw);ht=std::max(1,nh); BITMAPINFO i{}; i.bmiHeader={sizeof(BITMAPINFOHEADER),w,-ht,1,32,BI_RGB}; bm=CreateDIBSection(dc,&i,DIB_RGB_COLORS,&bits,0,0); old=SelectObject(dc,bm); }
void Surf::drop(){ if(dc){ if(bm){SelectObject(dc,old);DeleteObject(bm);bm=0;} DeleteDC(dc);dc=0;w=ht=0;} }
Surf::~Surf(){ if(dc){ if(bm){SelectObject(dc,old);DeleteObject(bm);} DeleteDC(dc);} }
void Surf::draw(std::function<void(G&)> f){ if(!bm)return; RECT r={0,0,w,ht}; rt->BindDC(dc,&r); rt->BeginDraw(); rt->SetTransform(D2D1::Matrix3x2F::Scale(gS,gS)); rt->Clear(D2D1::ColorF(0,0,0,0)); G g{rt,w/gS,ht/gS}; f(g); rt->EndDraw(); }
// Redraw and send one small area only (the moving sound bars), leaving the rest of the picture alone.
void Surf::drawPart(RECT r,std::function<void(G&)> f){ if(!bm)return; rt->BindDC(dc,&r); rt->BeginDraw(); rt->SetTransform(D2D1::Matrix3x2F::Scale(gS,gS)*D2D1::Matrix3x2F::Translation((float)-r.left,(float)-r.top)); rt->Clear(D2D1::ColorF(0,0,0,0)); G g{rt,w/gS,ht/gS}; f(g); rt->EndDraw(); }
void Surf::pushPart(RECT r){ if(!h)return; POINT z={0,0}; SIZE s={w,ht}; BLENDFUNCTION b={AC_SRC_OVER,0,alpha,AC_SRC_ALPHA}; UPDATELAYEREDWINDOWINFO i{sizeof i}; i.psize=&s; i.hdcSrc=dc; i.pptSrc=&z; i.pblend=&b; i.dwFlags=ULW_ALPHA; i.prcDirty=&r; if(!UpdateLayeredWindowIndirect(h,&i))push(); }
ID2D1Bitmap* exeIcon(const S&p){ static std::map<S,P<ID2D1Bitmap>> c; auto i=c.find(p); if(i!=c.end())return i->second; P<ID2D1Bitmap> b; HICON ic=0; UINT id=0; int z=gS>1.4f?64:48; if(!p.empty()&&PrivateExtractIcons(p.c_str(),0,z,z,&ic,&id,1,0)==1&&ic){ b=bmpFromIcon(ic); DestroyIcon(ic); } return c[p]=b; }
void Surf::push(int x,int y){ if(!h)return; POINT p={x,y},z={0,0}; SIZE s={w,ht}; BLENDFUNCTION b={AC_SRC_OVER,0,alpha,AC_SRC_ALPHA}; UpdateLayeredWindow(h,nullptr,&p,&s,dc,&z,0,&b,ULW_ALPHA); }
void Surf::push(){ if(!h)return; POINT z={0,0}; SIZE s={w,ht}; BLENDFUNCTION b={AC_SRC_OVER,0,alpha,AC_SRC_ALPHA}; UpdateLayeredWindow(h,nullptr,nullptr,&s,dc,&z,0,&b,ULW_ALPHA); }
void Surf::save(const S&file){ if(!wic())return; P<IWICStream> st; P<IWICBitmapEncoder> e; P<IWICBitmapFrameEncode> fr; P<IPropertyBag2> pb; gWic->CreateStream(&st); if(FAILED(st->InitializeFromFilename(file.c_str(),GENERIC_WRITE)))return; gWic->CreateEncoder(GUID_ContainerFormatPng,nullptr,&e); e->Initialize(st,WICBitmapEncoderNoCache);
  e->CreateNewFrame(&fr,&pb); fr->Initialize(pb); fr->SetSize(w,ht); WICPixelFormatGUID pf=GUID_WICPixelFormat32bppBGRA; fr->SetPixelFormat(&pf); GdiFlush(); std::vector<uint32_t> c((uint32_t*)bits,(uint32_t*)bits+(size_t)w*ht);
  for(auto&v:c){ uint32_t a=v>>24; if(a&&a<255){ auto u=[&](int s){return std::min<uint32_t>(255,((v>>s)&255)*255/a);}; v=(a<<24)|(u(16)<<16)|(u(8)<<8)|u(0);} } fr->WritePixels(ht,w*4,(UINT)c.size()*4,(BYTE*)c.data()); fr->Commit(); e->Commit(); }
HWND makeLayered(const wchar_t*cls,WNDPROC p,DWORD ex){ WNDCLASSEX c{sizeof c}; c.lpfnWndProc=p;c.hInstance=gInst;c.lpszClassName=cls;c.hCursor=LoadCursor(0,IDC_ARROW); RegisterClassEx(&c); return CreateWindowEx(WS_EX_LAYERED|WS_EX_TOOLWINDOW|ex,cls,L"",WS_POPUP,0,0,1,1,0,0,gInst,0); }
void blur(HWND h,bool on){ struct Acc{int st,fl;DWORD col;int an;}; struct Dat{int a;void*p;SIZE_T n;}; static auto f=(BOOL(WINAPI*)(HWND,Dat*))GetProcAddress(GetModuleHandle(L"user32"),"SetWindowCompositionAttribute"); if(!f)return; Acc a={on?4:0,0,0x01000000,0}; Dat d={19,&a,sizeof a}; f(h,&d); }
