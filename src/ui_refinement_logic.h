#pragma once
#include <array>
#include <algorithm>
namespace pet {
inline constexpr std::array<int,5> quickCountdownMinutes{5,10,15,30,60};
// Fixed 3/4 showcase zoom is applied by the caller to pet AND decorations.
inline float previewPetExtent(int percent,int dpi){return 96.f*std::clamp(percent,50,300)/100*std::max(1,dpi)/96;}
inline int boundedComboWidth(int available){return std::max(1,std::min(272,available));}
inline int restoredScroll(int previous,int extent,int viewport){return std::clamp(previous,0,std::max(0,extent-viewport));}
}
