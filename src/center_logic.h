#pragma once
#include "core.h"
namespace pet {
// Rebase only this externally changed field. Preserve an explicit local edit
// and all unrelated drafts; an untouched checkbox follows the live preference.
inline void syncCenterTopmost(Config&base,Config&draft,bool top){bool edited=draft.top!=base.top;base.top=top;if(!edited)draft.top=top;}
// Merge only explicitly edited fields. Running timers, current position and
// changes made via the notification-area quick menu are never stale-copied.
inline Config mergeCenterSettings(const Config&base,const Config&draft,const Config&live){
 Config result=live;auto merge=[&](auto&target,const auto&before,const auto&after){if(before!=after){if(target!=before)throw std::runtime_error(tr(TextId::SettingsConflict));target=after;}};
 merge(result.scale,base.scale,draft.scale);merge(result.opacity,base.opacity,draft.opacity);merge(result.top,base.top,draft.top);merge(result.pass,base.pass,draft.pass);merge(result.autoHide,base.autoHide,draft.autoHide);merge(result.showNameplate,base.showNameplate,draft.showNameplate);merge(result.dialogueEnabled,base.dialogueEnabled,draft.dialogueEnabled);merge(result.language,base.language,draft.language);merge(result.dialogueLanguage,base.dialogueLanguage,draft.dialogueLanguage);merge(result.uiTheme,base.uiTheme,draft.uiTheme);
 for(size_t i=0;i<25;++i){auto a=base.appearances[i].json().dump(),b=draft.appearances[i].json().dump();if(a!=b){if(live.appearances[i].json().dump()!=a)throw std::runtime_error(tr(TextId::SettingsConflict));result.appearances[i]=draft.appearances[i];}}
 for(size_t i=0;i<22;++i)merge(result.builtinNames[i],base.builtinNames[i],draft.builtinNames[i]);
 for(size_t i=0;i<3;++i){if(base.profiles[i].json().dump()!=draft.profiles[i].json().dump()){if(live.profiles[i].json().dump()!=base.profiles[i].json().dump())throw std::runtime_error(tr(TextId::SettingsConflict));result.profiles[i]=draft.profiles[i];}}
 if(base.pet!=draft.pet||base.coat!=draft.coat||base.activeCustom!=draft.activeCustom){result.pet=draft.pet;result.coat=draft.coat;result.activeCustom=draft.activeCustom;}result.syncName();return result;
}}
