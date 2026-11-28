#pragma once
#include "core.h"
#include <set>
namespace pet {
enum class MigrationResult{NoSource,Exists,Busy,Unsupported,Corrupt,Imported,Failed};
inline bool startupEnabled(int state){return state==2||state==4;}
inline bool startupMayEnable(int state){return state==0;}
inline std::vector<std::string> migrationAssets(const Config&c){std::set<std::string>names;for(const auto&profile:c.profiles)for(auto state:customStates){auto name=profile.files[state].str();if(!name.empty()){if(!customFileName(name))throw std::runtime_error("invalid migration asset");names.insert(name);}}return {names.begin(),names.end()};}
// The same transaction is used with the native IO and the power-loss model.
// Destination is published only by a no-replace atomic directory rename.
template<class IO> MigrationResult importProfile(IO&io){
 if(io.exists())return MigrationResult::Exists;
 if(!io.lockSource())return MigrationResult::Busy;
 try{auto document=io.readConfig();auto status=configStatus(document);if(status==ConfigLoadStatus::Unsupported)return MigrationResult::Unsupported;if(status!=ConfigLoadStatus::Success)return MigrationResult::Corrupt;
  Config imported;if(imported.load(document,true)!=ConfigLoadStatus::Success)return MigrationResult::Corrupt;imported.enableTimerModes();imported.startup=false;
  io.begin();for(const auto&name:migrationAssets(imported))io.copyAsset(name);auto text=imported.json().dump();if(text.size()>1024*1024)throw std::runtime_error("migration config too large");io.writeConfig(text);io.verifySource();io.commit();return MigrationResult::Imported;
 }catch(...){io.abort();return MigrationResult::Failed;}
}
}
