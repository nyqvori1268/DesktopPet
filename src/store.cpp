#include "store.h"
#include "build_config.h"
#include "custom_pet.h"
#include "form.h"
#include <appmodel.h>
#include <memory>
#include <winrt/Windows.ApplicationModel.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.Foundation.h>
namespace pet {
using winrt::Windows::ApplicationModel::StartupTask;
StoreApartment::StoreApartment(){try{winrt::init_apartment(winrt::apartment_type::single_threaded);}catch(...){throw std::runtime_error(tr(TextId::PackageRequired));}}
StoreApartment::~StoreApartment(){winrt::uninit_apartment();}
fs::path storeLocalFolder(){try{UINT32 length=0;LONG status=GetCurrentPackageFamilyName(&length,nullptr);if(status!=ERROR_INSUFFICIENT_BUFFER)throw std::runtime_error(tr(TextId::PackageRequired));std::wstring family(length,0);if(GetCurrentPackageFamilyName(&length,family.data())!=ERROR_SUCCESS)throw std::runtime_error(tr(TextId::PackageRequired));family.resize(length-1);if(family!=wide(PET_PACKAGE_FAMILY))throw std::runtime_error(tr(TextId::PackageRequired));return fs::path(winrt::Windows::Storage::ApplicationData::Current().LocalFolder().Path().c_str());}catch(const winrt::hresult_error&){throw std::runtime_error(tr(TextId::PackageRequired));}}
fs::path appData(){auto path=storeLocalFolder()/L"profile";fs::create_directories(path);return path;}
fs::path legacyDataFolder(){PWSTR raw=nullptr;if(FAILED(SHGetKnownFolderPath(FOLDERID_LocalAppData,KF_FLAG_NO_PACKAGE_REDIRECTION,nullptr,&raw)))throw std::runtime_error(tr(TextId::S180));std::unique_ptr<void,decltype(&CoTaskMemFree)>owned(raw,CoTaskMemFree);return fs::path(raw)/L"DesktopPet";}
ConfigPaths configPaths(){auto root=appData(),file=root/L"config.json",backup=root/L"config.recovery.json";return {fs::exists(file)?file:fs::path{},fs::exists(backup)?backup:fs::path{},file,backup};}
static winrt::fire_and_forget startupOperation(HWND notify,int operation){int state=-1;HRESULT error=S_OK;try{auto task=co_await StartupTask::GetAsync(L"DesktopPetStartup");auto actual=task.State();if(operation==1&&startupMayEnable(int(actual)))actual=co_await task.RequestEnableAsync();else if(operation==0){task.Disable();actual=task.State();}state=int(actual);}catch(const winrt::hresult_error&e){error=e.code();}catch(...){error=E_FAIL;}if(IsWindow(notify))PostMessageW(notify,StartupResult,WPARAM((state<0?255:state)|((operation==0||operation==1)?256:0)|(operation==2?512:0)),LPARAM(error));}
void requestStartup(bool enabled,HWND notify){startupOperation(notify,enabled?1:0);}
void requestStartupState(HWND notify,bool preferences){startupOperation(notify,preferences?2:-1);}
static void openLink(HWND owner,const std::wstring&uri){if(INT_PTR(ShellExecuteW(owner,L"open",uri.c_str(),nullptr,nullptr,SW_SHOWNORMAL))<=32)throw std::runtime_error(tr(TextId::LinkFailed));}
void openStore(HWND owner){openLink(owner,L"ms-windows-store://pdp/?ProductId="+wide(PET_STORE_ID));}
void openPrivacy(HWND owner){openLink(owner,wide(std::string(PET_PRIVACY_ROOT)+languageCode(uiLanguage())+".md"));}
DataPathLock::DataPathLock(const fs::path&directory){try{auto full=fs::absolute(directory).lexically_normal();if(full.root_name().wstring().size()!=2)throw std::runtime_error(tr(TextId::MigrationFailed));std::vector<fs::path>paths;for(auto p=full;!p.empty();p=p.parent_path()){paths.push_back(p);if(p==p.root_path())break;}std::reverse(paths.begin(),paths.end());handles.reserve(paths.size());for(auto&p:paths){HANDLE file=CreateFileW(p.c_str(),FILE_LIST_DIRECTORY|FILE_READ_ATTRIBUTES,FILE_SHARE_READ|FILE_SHARE_WRITE,nullptr,OPEN_EXISTING,FILE_FLAG_BACKUP_SEMANTICS|FILE_FLAG_OPEN_REPARSE_POINT,nullptr);if(file==INVALID_HANDLE_VALUE)throw std::runtime_error(tr(TextId::MigrationFailed));handles.push_back(file);BY_HANDLE_FILE_INFORMATION info{};if(!GetFileInformationByHandle(file,&info)||!(info.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)||(info.dwFileAttributes&FILE_ATTRIBUTE_REPARSE_POINT))throw std::runtime_error(tr(TextId::MigrationFailed));}}catch(...){for(auto file:handles)CloseHandle(file);throw;}}
DataPathLock::~DataPathLock(){for(auto file:handles)CloseHandle(file);}
std::vector<unsigned char>readDataFile(const fs::path&path,size_t limit){DataPathLock directory(path.parent_path());HANDLE file=CreateFileW(path.c_str(),GENERIC_READ,FILE_SHARE_READ,nullptr,OPEN_EXISTING,FILE_FLAG_OPEN_REPARSE_POINT,nullptr);if(file==INVALID_HANDLE_VALUE)throw std::runtime_error(tr(TextId::MigrationFailed));try{BY_HANDLE_FILE_INFORMATION info{};LARGE_INTEGER size{};if(!GetFileInformationByHandle(file,&info)||GetFileType(file)!=FILE_TYPE_DISK||(info.dwFileAttributes&(FILE_ATTRIBUTE_REPARSE_POINT|FILE_ATTRIBUTE_DIRECTORY))||info.nNumberOfLinks!=1||!GetFileSizeEx(file,&size)||size.QuadPart<0||uint64_t(size.QuadPart)>limit)throw std::runtime_error(tr(TextId::MigrationFailed));std::vector<unsigned char>bytes(size_t(size.QuadPart));DWORD got=0;if(!bytes.empty()&&(!ReadFile(file,bytes.data(),DWORD(bytes.size()),&got,nullptr)||got!=bytes.size()))throw std::runtime_error(tr(TextId::MigrationFailed));CloseHandle(file);return bytes;}catch(...){CloseHandle(file);throw;}}
struct NativeMigration{
 fs::path source,assets,destination,staging;HANDLE legacy=nullptr;std::vector<unsigned char>snapshot;std::vector<fs::path>written;std::unique_ptr<DataPathLock>sourceLock,assetsLock,destinationLock;
 ~NativeMigration(){abort();if(legacy)CloseHandle(legacy);}
 bool exists(){return fs::exists(destination);}
 bool lockSource(){legacy=CreateMutexW(nullptr,FALSE,L"Local\\DesktopPet.SingleInstance");if(!legacy)throw std::runtime_error(tr(TextId::MigrationFailed));if(GetLastError()==ERROR_ALREADY_EXISTS)return false;sourceLock=std::make_unique<DataPathLock>(source);destinationLock=std::make_unique<DataPathLock>(destination.parent_path());if(fs::exists(assets))assetsLock=std::make_unique<DataPathLock>(assets);return true;}
 Json readConfig(){snapshot=readDataFile(source/L"config.json",1024*1024);return Json::parse(std::string(snapshot.begin(),snapshot.end()));}
 void begin(){staging=destination.parent_path()/wide(".migration-"+randomId());if(!fs::create_directory(staging))throw std::runtime_error(tr(TextId::MigrationFailed));fs::create_directory(staging/L"custom-pets");}
 void copyAsset(const std::string&name){auto local=source/L"custom-pets"/wide(name);if(!fs::exists(local))local=assets/wide(name);auto bytes=readDataFile(local,8*1024*1024);if(sha256(bytes)!=name.substr(0,64))throw std::runtime_error(tr(TextId::MigrationFailed));inspectImage(bytes);auto path=staging/L"custom-pets"/wide(name);written.push_back(path);atomicWrite(path,bytes.data(),bytes.size());std::vector<unsigned char>().swap(bytes);auto decoded=decodeCustom(path);if(decoded.frames.empty())throw std::runtime_error(tr(TextId::MigrationFailed));}
 void writeConfig(const std::string&text){for(auto name:{L"config.json",L"config.recovery.json"}){auto path=staging/name;written.push_back(path);writeText(path,text);}}
 void verifySource(){if(readDataFile(source/L"config.json",1024*1024)!=snapshot)throw std::runtime_error(tr(TextId::MigrationFailed));}
 void commit(){if(!MoveFileExW(staging.c_str(),destination.c_str(),MOVEFILE_WRITE_THROUGH))throw std::runtime_error(tr(TextId::MigrationFailed));staging.clear();written.clear();}
 void abort()noexcept{if(staging.empty())return;std::error_code error;for(auto&file:written)fs::remove(file,error);fs::remove(staging/L"custom-pets",error);fs::remove(staging,error);staging.clear();written.clear();}
};
MigrationResult migrateData(const fs::path&source,const fs::path&assets,const fs::path&destination){try{NativeMigration io;io.source=source;io.assets=assets;io.destination=destination;return importProfile(io);}catch(...){return MigrationResult::Failed;}}
static fs::path pickFolder(){
 winrt::com_ptr<IFileOpenDialog>dialog;
 if(FAILED(CoCreateInstance(CLSID_FileOpenDialog,nullptr,CLSCTX_INPROC_SERVER,__uuidof(IFileOpenDialog),dialog.put_void())))throw std::runtime_error(tr(TextId::MigrationFailed));
 fs::path result;DWORD options=0;HRESULT status=dialog->GetOptions(&options);
 if(SUCCEEDED(status))status=dialog->SetOptions(options|FOS_PICKFOLDERS|FOS_FORCEFILESYSTEM|FOS_DONTADDTORECENT);
 if(SUCCEEDED(status))status=dialog->SetTitle(tw(TextId::MigrationPick));
 if(SUCCEEDED(status))status=dialog->Show(nullptr);
 if(SUCCEEDED(status)){winrt::com_ptr<IShellItem>item;status=dialog->GetResult(item.put());if(SUCCEEDED(status)){PWSTR path=nullptr;status=item->GetDisplayName(SIGDN_FILESYSPATH,&path);std::unique_ptr<void,decltype(&CoTaskMemFree)>owned(path,CoTaskMemFree);if(SUCCEEDED(status))result=path;}}
 if(FAILED(status)&&status!=HRESULT_FROM_WIN32(ERROR_CANCELLED))throw std::runtime_error(tr(TextId::MigrationFailed));return result;
}
bool prepareStoreData(HINSTANCE instance){auto destination=storeLocalFolder()/L"profile";if(fs::exists(destination))return true;auto old=legacyDataFolder();fs::path source;if(fs::exists(old/L"config.json"))source=old;else{if(!localizedMessage(nullptr,instance,TextId::MigrationTitle,[]{return std::wstring(tw(TextId::MigrationQuestion));},true))return true;source=pickFolder();if(source.empty())return false;}
 auto result=migrateData(source,old/L"custom-pets",destination);TextId message=result==MigrationResult::Imported?TextId::MigrationSuccess:result==MigrationResult::Busy?TextId::MigrationBusy:result==MigrationResult::Unsupported?TextId::MigrationUnsupported:TextId::MigrationFailed;localizedMessage(nullptr,instance,TextId::MigrationTitle,[message]{return std::wstring(tw(message));},false);return result==MigrationResult::Imported||result==MigrationResult::Exists;
}
}
