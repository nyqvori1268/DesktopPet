#pragma once
#include "decoration.h"
#include "ui_refinement_logic.h"
#include <memory>
namespace pet {
// Two bounded preview rasters. Pet animation invalidates the canvas, not fonts,
// text measurement or decoration bitmaps. Alpha is composed separately.
class DecorationPreview{
 std::unique_ptr<Gdiplus::Bitmap> image;std::unique_ptr<Gdiplus::ImageAttributes> attributes;PanelStyle cached;std::wstring cachedText;int width=0,height=0,density=0,themeKey=0,alpha=-1;Language language=Language::ZhTW;bool cachedBubble=false;
#ifdef PET_TEXT_SCALING_TESTING
 unsigned builds=0;int rasterFont=0;
#endif
public:
#ifdef PET_TEXT_SCALING_TESTING
 unsigned testBuilds()const{return builds;}int testFont()const{return rasterFont;}const void*testImage()const{return image.get();}
#endif
 void clear(){image.reset();attributes.reset();alpha=-1;}
 PreviewSize prepare(const PanelStyle&look,const UITheme&theme,int dpi,const std::wstring&text,float availableWidth,float maxHeight,bool bubble){
  auto style=look;style.opacity=100;int w=std::max(1,int(availableWidth)),h=std::max(1,int(maxHeight)),key=(theme.dark?1:0)|(theme.contrast?2:0);using namespace Gdiplus;
  if(!image||!(cached==style)||cachedText!=text||width!=w||height!=h||density!=dpi||themeKey!=key||language!=uiLanguage()||cachedBubble!=bubble){
   image.reset();cached=style;cachedText=text;width=w;height=h;density=dpi;themeKey=key;language=uiLanguage();cachedBubble=bubble;auto pad=bubble?decorationInsets(decorationIndex(style.id),dpi,true):nameplateInsets(style,dpi);int pixels=std::max(1,MulDiv(style.font,dpi,96));Bitmap measuring(1,1,PixelFormat32bppPARGB);Graphics measure(&measuring);StringFormat format;format.SetAlignment(StringAlignmentCenter);format.SetLineAlignment(StringAlignmentCenter);format.SetTrimming(StringTrimmingNone);RectF bounds;
   int boxWidth=w;auto measureAt=[&](int limit){Font font(uiFontName(),float(pixels),FontStyleRegular,UnitPixel);measure.MeasureString(text.c_str(),int(text.size()),&font,RectF(0,0,float(std::max(1,limit-2*pad.x)),100000),&format,&bounds);};auto fit=[&]{measureAt(w);boxWidth=std::clamp(int(std::ceil(bounds.Width))+2*pad.x,1,w);measureAt(boxWidth);};fit();while(pixels>1&&bounds.Height+2*pad.y+pad.tail>h){--pixels;fit();}int boxHeight=std::clamp(int(std::ceil(bounds.Height))+2*pad.y+pad.tail,1,h);image=std::make_unique<Bitmap>(boxWidth,boxHeight,PixelFormat32bppPARGB);if(image->GetLastStatus()!=Ok){image.reset();throw std::runtime_error(tr(TextId::S060));}Graphics g(image.get());g.Clear(Color(0,0,0,0));g.SetSmoothingMode(SmoothingModeAntiAlias);g.SetTextRenderingHint(TextRenderingHintAntiAliasGridFit);if(bubble)drawDecoration(g,RectF(0,0,float(boxWidth),float(boxHeight)),style,theme,dpi,true);else drawNameplateFrame(g,RectF(0,0,float(boxWidth),float(boxHeight)),style,theme,dpi);Font font(uiFontName(),float(pixels),FontStyleRegular,UnitPixel);SolidBrush ink(vectorColor(paletteFor(style,theme,bubble).text));g.DrawString(text.c_str(),int(text.size()),&font,RectF(float(pad.x),float(pad.y),float(std::max(1,boxWidth-2*pad.x)),float(std::max(1,boxHeight-2*pad.y-pad.tail))),&format,&ink);alpha=-1;
#ifdef PET_TEXT_SCALING_TESTING
 ++builds;rasterFont=pixels;
#endif
  }
  return size();
 }
 PreviewSize size()const{return image?PreviewSize{float(image->GetWidth()),float(image->GetHeight())}:PreviewSize{};}
 void drawPrepared(Gdiplus::Graphics&target,Gdiplus::RectF destination,int opacity){using namespace Gdiplus;if(!image)return;
  if(!attributes)attributes=std::make_unique<ImageAttributes>();if(alpha!=opacity){ColorMatrix matrix{};for(int i=0;i<5;++i)matrix.m[i][i]=1;matrix.m[3][3]=float(opacity)/100;attributes->SetColorMatrix(&matrix);alpha=opacity;}
  float iw=float(image->GetWidth()),ih=float(image->GetHeight());attributes->SetWrapMode(WrapModeTileFlipXY);destination.X=std::round(destination.X);destination.Y=std::round(destination.Y);target.SetInterpolationMode(InterpolationModeHighQualityBicubic);target.SetPixelOffsetMode(PixelOffsetModeHalf);target.DrawImage(image.get(),destination,0,0,iw,ih,UnitPixel,attributes.get());
 }
 void draw(Gdiplus::Graphics&target,const PanelStyle&look,const UITheme&theme,int dpi,const std::wstring&text,float availableWidth,float maxHeight,float xCenter,float y,bool bubble,int opacity){auto natural=prepare(look,theme,dpi,text,availableWidth,maxHeight,bubble);drawPrepared(target,{xCenter-natural.w/2,y,natural.w,natural.h},opacity);}
};
}
