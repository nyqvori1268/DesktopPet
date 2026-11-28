#include "store.h"
#include "custom_pet.h"
#include <iostream>
using namespace pet;
static void require(bool ok,const char*text){if(!ok)throw std::runtime_error(text);}
int wmain(){fs::path root;try{
 require(secureDllLoading(),"DLL policy");root=fs::temp_directory_path()/L"DesktopPet-store-tests"/wide(randomId());fs::create_directories(root/L"old/custom-pets");
 Config source;source.rename("名🐾");source.enableTimerModes();source.timers.at(Mode::Countdown).start(1000);source.startup=true;
 auto data=readBytes(fs::path(PET_TEST_FIXTURES)/L"alpha.png");auto name=sha256(data)+".png";source.profiles[2].files["idle"]=name;source.profiles[2].fileLabels["idle"]="原圖.png";
 auto asset=root/L"old/custom-pets"/wide(name);atomicWrite(asset,data.data(),data.size());auto config=root/L"old/config.json";writeText(config,source.json().dump());auto original=readBytes(config);
 auto result=migrateData(root/L"old",root/L"old/custom-pets",root/L"profile");require(result==MigrationResult::Imported,"valid migration");require(readBytes(config)==original&&readBytes(asset)==data,"old bytes unchanged");require(readBytes(root/L"profile/custom-pets"/wide(name))==data,"hash addressed GIF/PNG copied exactly");Config restored;require(restored.load(Json::parse(readText(root/L"profile/config.json")),true)==ConfigLoadStatus::Success,"new config readable");source.startup=false;require(restored.json().dump()==source.json().dump(),"all data/timers preserved except startup consent");require(readBytes(root/L"profile/config.json")==readBytes(root/L"profile/config.recovery.json"),"recovery copy initialized");
 require(migrateData(root/L"old",root/L"old/custom-pets",root/L"profile")==MigrationResult::Exists,"existing Store data never overwritten");
 for(int schema:{2,99}){auto document=source.json();document["schema"]=schema;writeText(config,document.dump());auto before=readBytes(config);require(migrateData(root/L"old",root/L"old/custom-pets",root/L"future")==MigrationResult::Unsupported,"future schema blocked");require(readBytes(config)==before&&!fs::exists(root/L"future"),"future bytes unchanged and no partial destination");}
 writeText(config,source.json().dump());writeText(asset,"corrupt");require(migrateData(root/L"old",root/L"old/custom-pets",root/L"bad")==MigrationResult::Failed&&!fs::exists(root/L"bad"),"hash failure publishes nothing");atomicWrite(asset,data.data(),data.size());
 {DataPathLock lock(root/L"old");require(!MoveFileW((root/L"old").c_str(),(root/L"moved").c_str()),"source directory cannot be exchanged during migration");}
 auto link=root/L"hardlink.png";require(CreateHardLinkW(link.c_str(),asset.c_str(),nullptr)!=FALSE,"NTFS link fixture");bool rejected=false;try{readDataFile(asset);}catch(...){rejected=true;}require(rejected,"hardlink rejected");fs::remove(link);
 // An existing legacy instance mutex, including a concurrently starting one,
 // forbids the migration. Product does not kill or modify the other process.
 HANDLE old=CreateMutexW(nullptr,FALSE,L"Local\\DesktopPet.SingleInstance");require(old!=nullptr,"old instance guard");require(migrateData(root/L"old",root/L"old/custom-pets",root/L"busy")==MigrationResult::Busy&&!fs::exists(root/L"busy"),"concurrent old instance blocked");CloseHandle(old);
 fs::remove_all(root);std::cout<<"PASS native Store migration, content SHA, byte preservation, atomic publish, unsupported schema, parent locks, hardlink refusal and legacy coexistence guard\n";return 0;
 }catch(const std::exception&e){if(!root.empty()){std::error_code error;fs::remove_all(root,error);}std::cerr<<e.what()<<"\n";return 1;}}
