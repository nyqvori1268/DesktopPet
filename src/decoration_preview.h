#pragma once
#include "decoration.h"
#include <memory>
namespace pet {
// Two bounded preview rasters. Pet animation invalidates the canvas, not fonts,
// text measurement or decoration bitmaps. Alpha is composed separately.
class DecorationPreview{
 std::unique_ptr<Gdiplus::Bitmap> image;std::unique_ptr<Gdiplus::ImageAttributes> attributes;PanelStyle cached;std::wstring cachedText;int width=0,height=0,density=0,themeKey=0,alpha=-1;Language language=Language::ZhTW;
public:
 void clear(){image.reset();attributes.reset();alpha=-1;}
 void draw(Gdiplus::Graphics&target,const PanelStyle&look,const UITheme&theme,int dpi,const std::wstring&text,float availableWidth,float maxHeight,float xCenter,float y,bool bubble,int opacity){
  auto style=look;style.opacity=100;int w=std::max(1,int(availableWidth)),h=std::max(1,int(maxHeight)),key=(theme.dark?1:0)|(theme.contrast?2:0);using namespace Gdiplus;
  if(!image||!(cached==style)||cachedText!=text||width!=w||height!=h||density!=dpi||themeKey!=key||language!=uiLanguage()){
   image.reset();cached=style;cachedText=text;width=w;height=h;density=dpi;themeKey=key;language=uiLanguage();auto pad=bubble?decorationInsets(decorationIndex(style.id),dpi,true):nameplateInsets(style,dpi);int pixels=std::max(1,MulDiv(style.font,dpi,96));Bitmap measuring(1,1,PixelFormat32bppPARGB);Graphics measure(&measuring);StringFormat format;format.SetAlignment(StringAlignmentCenter);format.SetLineAlignment(StringAlignmentCenter);format.SetTrimming(StringTrimmingNone);RectF bounds;
   auto fit=[&]{Font font(uiFontName(),float(pixels),FontStyleRegular,UnitPixel);measure.MeasureString(text.c_str(),int(text.size()),&font,RectF(0,0,float(std::max(1,w-2*pad.x)),100000),&format,&bounds);};fit();while(pixels>1&&bounds.Height+2*pad.y+pad.tail>h){--pixels;fit();}int boxWidth=std::clamp(int(std::ceil(bounds.Width))+2*pad.x,1,w),boxHeight=std::clamp(int(std::ceil(bounds.Height))+2*pad.y+pad.tail,1,h);image=std::make_unique<Bitmap>(boxWidth,boxHeight,PixelFormat32bppPARGB);if(image->GetLastStatus()!=Ok){image.reset();throw std::runtime_error(tr(TextId::S060));}Graphics g(image.get());g.Clear(Color(0,0,0,0));g.SetSmoothingMode(SmoothingModeAntiAlias);g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);if(bubble)drawDecoration(g,RectF(0,0,float(boxWidth),float(boxHeight)),style,theme,dpi,true);else drawNameplateFrame(g,RectF(0,0,float(boxWidth),float(boxHeight)),style,theme,dpi);Font font(uiFontName(),float(pixels),FontStyleRegular,UnitPixel);SolidBrush ink(vectorColor(paletteFor(style,theme,bubble).text));g.DrawString(text.c_str(),int(text.size()),&font,RectF(float(pad.x),float(pad.y),float(std::max(1,boxWidth-2*pad.x)),float(std::max(1,boxHeight-2*pad.y-pad.tail))),&format,&ink);alpha=-1;
  }
  if(!attributes)attributes=std::make_unique<ImageAttributes>();if(alpha!=opacity){ColorMatrix matrix{};for(int i=0;i<5;++i)matrix.m[i][i]=1;matrix.m[3][3]=float(opacity)/100;attributes->SetColorMatrix(&matrix);alpha=opacity;}
  float iw=float(image->GetWidth()),ih=float(image->GetHeight());target.DrawImage(image.get(),RectF(xCenter-iw/2,y,iw,ih),0,0,iw,ih,UnitPixel,attributes.get());
 }
};
}
