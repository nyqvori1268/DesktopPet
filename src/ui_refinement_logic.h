#pragma once
#include <array>
#include <algorithm>
#include <cmath>
namespace pet {
inline constexpr std::array<int,5> quickCountdownMinutes{5,10,15,30,60};
// Canonical pet extent. Presentation fitting never changes saved font/scale values.
inline float previewPetExtent(int percent,int dpi){return 96.f*std::clamp(percent,50,300)/100*std::max(1,dpi)/96;}
struct PreviewSize{float w=0,h=0;};
struct PreviewBox{float x=0,y=0,w=0,h=0;};
struct PreviewGroup{PreviewBox bubble,pet,nameplate,bounds;float zoom=1;};
inline bool previewVisible(PreviewSize size){return std::isfinite(size.w)&&std::isfinite(size.h)&&size.w>0&&size.h>0;}
inline PreviewSize previewPetSize(float extent,int visibleWidth,int visibleHeight){if(visibleWidth<=0||visibleHeight<=0||extent<=0)return {};float ratio=extent/std::max(visibleWidth,visibleHeight);return {visibleWidth*ratio,visibleHeight*ratio};}
inline PreviewSize previewGroupSize(PreviewSize pet,PreviewSize bubble,PreviewSize nameplate,float gap){PreviewSize result;int count=0;for(auto size:{bubble,pet,nameplate})if(previewVisible(size)){result.w=std::max(result.w,size.w);result.h+=size.h;++count;}result.h+=std::max(0,count-1)*std::max(0.f,gap);return result;}
inline PreviewGroup layoutPreviewGroup(float width,float height,PreviewSize pet,PreviewSize bubble,PreviewSize nameplate,float gap=8,float margin=8){
 PreviewGroup result;auto natural=previewGroupSize(pet,bubble,nameplate,gap);if(!previewVisible(natural))return result;
 float availableWidth=std::max(1.f,width-2*margin),availableHeight=std::max(1.f,height-2*margin);result.zoom=std::min({1.f,availableWidth/natural.w,availableHeight/natural.h});
 result.bounds={(width-natural.w*result.zoom)/2,(height-natural.h*result.zoom)/2,natural.w*result.zoom,natural.h*result.zoom};float y=result.bounds.y;bool first=true;
 auto put=[&](PreviewSize size,PreviewBox&box){if(!previewVisible(size))return;if(!first)y+=gap*result.zoom;box={(width-size.w*result.zoom)/2,y,size.w*result.zoom,size.h*result.zoom};y+=box.h;first=false;};put(bubble,result.bubble);put(pet,result.pet);put(nameplate,result.nameplate);return result;
}
// Grow the scrollable preview before reducing text below an 80% presentation.
// Width remains the hard constraint; canonical text rasters stay independent.
inline float preferredPreviewHeight(float width,float availableHeight,PreviewSize pet,PreviewSize bubble,PreviewSize nameplate,float dip=1){
 auto natural=previewGroupSize(pet,bubble,nameplate,8*dip);float margin=16*dip;
 if(!previewVisible(natural))return 128*dip;
 float zoom=std::min(1.f,std::max(1.f,width-margin)/natural.w),readable=std::min(zoom,.8f);
 float desired=natural.h*zoom+margin,softLimit=std::max(232*dip,availableHeight-32*dip),readableHeight=natural.h*readable+margin;
 float minimum=previewVisible(bubble)&&previewVisible(nameplate)?232*dip:128*dip;
 return std::max(minimum,std::min(desired,std::max(softLimit,readableHeight)));
}
// Fixed presentation; desktop size/opacity are Apply-only draft fields.
inline constexpr int centerPetScale=100,centerPetOpacity=100;
inline int boundedPetSliderWidth(int available){return std::max(1,std::min(320,available));}
inline int boundedComboWidth(int available){return std::max(1,std::min(272,available));}
inline int restoredScroll(int previous,int extent,int viewport){return std::clamp(previous,0,std::max(0,extent-viewport));}
}
