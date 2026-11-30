#pragma once
#include "core.h"
namespace pet {
// Operate on a caller-owned draft; the stored profile changes only after OK.
inline void setCustomAction(CustomProfile&draft,int state,const std::string&file,const std::string&label={}){
 if(!draft.ready())throw std::runtime_error(tr(TextId::IdleRequired));
 if(state<1||state>6||(!file.empty()&&!customFileName(file)))throw std::runtime_error(tr(TextId::S030));
 draft.files[customStates[state]]=file;draft.fileLabels[customStates[state]]=file.empty()?std::string{}:clipUtf8(label,240);
}
// Stable storage/action order: UI examples never become profile assets.
inline bool customActionPresent(const CustomProfile&profile,int state){return state>=0&&state<7&&customFileName(profile.files[customStates[size_t(state)]].str());}
inline bool canImportCustomAction(const CustomProfile&profile,int state){return state>=0&&state<7&&(state==0||profile.ready());}
inline bool customIdleDependents(const CustomProfile&profile){for(int i=1;i<7;++i)if(customActionPresent(profile,i))return true;return false;}
inline bool removeCustomAction(CustomProfile&profile,int state,bool confirmDependents=false){
 if(state<0||state>6)throw std::runtime_error(tr(TextId::S030));
 if(state==0&&customIdleDependents(profile)&&!confirmDependents)return false;
 for(int i=state==0?0:state;i<(state==0?7:state+1);++i){profile.files[customStates[size_t(i)]]="";profile.fileLabels[customStates[size_t(i)]]="";}return true;
}
using DialogueBuffers=std::array<std::array<std::string,8>,3>;
inline CustomProfile editedDialogues(const CustomProfile&original,const DialogueBuffers&buffers,bool enabled){auto draft=original;draft.dialogueEnabled=enabled;for(int language=0;language<3;++language)for(size_t state=0;state<8;++state){Json::Array lines;for(auto&line:dialogueLines(buffers[size_t(language)][state],true))lines.emplace_back(line);draft.setDialogue(Language(language),dialogueStates[state],lines);}return draft;}
}
