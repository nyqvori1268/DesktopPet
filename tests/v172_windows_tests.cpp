#include "nameplate.h"
#include "bubble_renderer.h"
#include "decoration_preview.h"
#include <iostream>
using namespace pet;
static unsigned checks=0;
static void require(bool value,const char*why){++checks;if(!value)throw std::runtime_error(why);}
int wmain(){ULONG_PTR token=0;try{
 require(secureDllLoading(),"DLL policy");SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);Gdiplus::GdiplusStartupInput init;require(Gdiplus::GdiplusStartup(&token,&init,nullptr)==Gdiplus::Ok,"GDI+ startup");
 unsigned cases=0;
 for(int language=0;language<3;++language){setUILanguage(Language(language));for(int dpi:{96,120,144,192,288,384})for(int font:{10,14,18,24})for(int style=0;style<12;++style)for(bool longText:{false,true}){
  Config c;c.setLanguage(Language(language));c.rename(language==0?(longText?"中文日文混合":"貓"):language==1?(longText?"WWWWWWWWWWWW":"A"):(longText?"あいうえおか":"あ"));c.appearance().nameplate.font=font;c.appearance().nameplate.id=decorationIds[size_t(style)];c.appearance().bubble.font=font;c.appearance().bubble.id=decorationIds[size_t(style)];
  auto speech=language==0?(longText?L"第一行台詞\n第二行提醒內容":L"好"):language==1?(longText?L"First line of dialogue\nSecond reminder line":L"Hi"):(longText?L"最初のセリフ\n次のリマインダー":L"はい");
  {Nameplate plate;BubbleRenderer bubble;c.scale=50;plate.testPrepare(c,dpi,uiPixels(1200,dpi));bubble.prepare(nullptr,speech,c.appearance().bubble,dpi,uiPixels(900,dpi),uiPixels(600,dpi),true,uiPixels(100,dpi));auto psize=plate.testSize(),bsize=bubble.size();auto pbitmap=plate.testBitmap(),bbitmap=bubble.testBitmap();auto pbuilds=plate.testBuilds(),bbuilds=bubble.testBuilds();
   require(plate.testFont()==uiPixels(font,dpi)&&bubble.testFont()==uiPixels(font,dpi),"actual raster uses exact configured font at current DPI");
   Gdiplus::Bitmap measuring(1,1,PixelFormat32bppPARGB);Gdiplus::Graphics g(&measuring);g.SetPageUnit(Gdiplus::UnitPixel);g.SetTextRenderingHint(Gdiplus::TextRenderingHintAntiAliasGridFit);Gdiplus::Font measuredFont(uiFontName(),float(uiPixels(font,dpi)),Gdiplus::FontStyleRegular,Gdiplus::UnitPixel);Gdiplus::StringFormat format;format.SetFormatFlags(Gdiplus::StringFormatFlagsNoWrap|Gdiplus::StringFormatFlagsMeasureTrailingSpaces);Gdiplus::RectF extent;auto name=wide(c.effectiveName());g.MeasureString(name.c_str(),int(name.size()),&measuredFont,Gdiplus::PointF(0,0),&format,&extent);auto m=nameplateMetrics(dpi,0,font);auto insets=decorationInsets(style,dpi,false);if(style){m.padX=std::max(m.padX,insets.x);m.padY=std::max(m.padY,insets.y);}auto expected=nameplateSize(extent.Width,extent.Height,m);require(psize.w==expected.w&&psize.h==expected.h,"full measured name and compact style padding determine real raster dimensions");
   for(int scale:{50,75,100,150,200,300}){c.scale=scale;plate.testPrepare(c,dpi,uiPixels(1200,dpi));bubble.prepare(nullptr,speech,c.appearance().bubble,dpi,uiPixels(900,dpi),uiPixels(600-scale/10,dpi),true,uiPixels(100,dpi));auto p=plate.testSize(),b=bubble.size();require(p.w==psize.w&&p.h==psize.h&&b.w==bsize.w&&b.h==bsize.h,"all24 style raster sizes invariant over six pet scales");require(plate.testBuilds()==pbuilds&&bubble.testBuilds()==bbuilds&&plate.testBitmap()==pbitmap&&bubble.testBitmap()==bbitmap,"scale/room-only update reuses actual bitmap without measurement/redraw");require(plate.testFont()==uiPixels(font,dpi)&&bubble.testFont()==uiPixels(font,dpi),"small pet never reduces font");}
  }++cases;
 }}
 require(cases==1728,"complete three-language,six-DPI,four-font,twelve-pair,short/long matrix");
 // Existing v170/v171 resource stress tests remain unchanged. Additional text-
 // scaling churn keeps their +8 warm resource limits, never relaxes them.
 DWORD gdi=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS),user=GetGuiResources(GetCurrentProcess(),GR_USEROBJECTS);
 for(int pass=0;pass<20;++pass){{Config c;Nameplate plate;BubbleRenderer bubble;for(int scale:{50,75,100,150,200,300}){c.scale=scale;plate.testPrepare(c,96,1200);bubble.prepare(nullptr,L"Reminder\nSecond line",c.appearance().bubble,96,900,600-scale/10,true,100);}}auto gd=GetGuiResources(GetCurrentProcess(),GR_GDIOBJECTS),us=GetGuiResources(GetCurrentProcess(),GR_USEROBJECTS);std::cerr<<"[GDI TRACE] v172 after-destructor pass="<<pass<<" GDI="<<gd<<" USER="<<us<<"\n";require(gd<=gdi+8&&us<=user+8,"twenty scaling/raster destruction cycles preserve +8 limits");}
 Gdiplus::GdiplusShutdown(token);token=0;std::cout<<"PASS "<<checks<<" native independent font/raster/cache assertions across1728 cases and20 resource cycles\n";return 0;
}catch(const std::exception&e){if(token)Gdiplus::GdiplusShutdown(token);std::cerr<<e.what()<<" after "<<checks<<"\n";return 1;}}
