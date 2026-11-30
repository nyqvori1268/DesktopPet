#pragma once
#include <array>
#include <algorithm>
namespace pet {
inline constexpr std::array<int,5> quickCountdownMinutes{5,10,15,30,60};
inline int boundedComboWidth(int available){return std::max(1,std::min(272,available));}
inline int restoredScroll(int previous,int extent,int viewport){return std::clamp(previous,0,std::max(0,extent-viewport));}
}
