#include "platform.h"
#include "settings_logic.h"
#include "build_config.h"
#include <bcrypt.h>
#include <fstream>
#include <memory>
namespace pet {
bool secureDllLoading(){return SetDllDirectoryW(L"")&&SetDefaultDllDirectories(LOAD_LIBRARY_SEARCH_SYSTEM32);}
Language windowsDisplayLanguage(){wchar_t locale[LOCALE_NAME_MAX_LENGTH]{};if(!LCIDToLocaleName(MAKELCID(GetUserDefaultUILanguage(),SORT_DEFAULT),locale,LOCALE_NAME_MAX_LENGTH,0))return Language::EnUS;return detectDisplayLanguage(utf8(locale));}
void broadcastLanguageChange(Language previous){EnumThreadWindows(GetCurrentThreadId(),[](HWND window,LPARAM old)->BOOL{SendMessageW(window,LanguageChanged,WPARAM(old),0);return TRUE;},LPARAM(previous));}
std::wstring wide(const std::string&s){if(s.empty())return {};int n=MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,s.data(),int(s.size()),nullptr,0);if(!n)throw std::runtime_error(tr(TextId::S177));std::wstring w(n,0);MultiByteToWideChar(CP_UTF8,MB_ERR_INVALID_CHARS,s.data(),int(s.size()),w.data(),n);return w;}
std::string utf8(const std::wstring&s){if(s.empty())return {};int n=WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,s.data(),int(s.size()),nullptr,0,nullptr,nullptr);if(!n)throw std::runtime_error(tr(TextId::S178));std::string r(n,0);WideCharToMultiByte(CP_UTF8,WC_ERR_INVALID_CHARS,s.data(),int(s.size()),r.data(),n,nullptr,nullptr);return r;}
fs::path executable(){std::wstring w(32768,0);DWORD n=GetModuleFileNameW(nullptr,w.data(),DWORD(w.size()));if(!n||n>=w.size())throw std::runtime_error(tr(TextId::S179));w.resize(n);return fs::path(w);}
std::string randomId(){unsigned char b[16];if(BCryptGenRandom(nullptr,b,16,BCRYPT_USE_SYSTEM_PREFERRED_RNG)<0)throw std::runtime_error(tr(TextId::S181));const char*h="0123456789abcdef";std::string s;for(auto c:b){s+=h[c>>4];s+=h[c&15];}return s;}
void rejectReparse(const fs::path&p){auto q=fs::absolute(p);for(auto i=q;i!=i.root_path()&&!i.empty();i=i.parent_path()){auto a=GetFileAttributesW(i.c_str());if(a!=INVALID_FILE_ATTRIBUTES&&(a&FILE_ATTRIBUTE_REPARSE_POINT))throw std::runtime_error(tr(TextId::S182));}}
static ConfigLoadStatus inspectConfigFile(const fs::path&path,Json*document=nullptr){
 if(path.empty())return ConfigLoadStatus::Missing;
 try{if(!fs::exists(path))return ConfigLoadStatus::Missing;auto j=Json::parse(readText(path));auto status=configStatus(j);if(status==ConfigLoadStatus::Missing)status=ConfigLoadStatus::Corrupt;if(document)*document=std::move(j);return status;}catch(const std::exception&){return ConfigLoadStatus::Corrupt;}
}
ConfigReadResult readConfig(const ConfigPaths&paths,Config&config,bool restore){
 ConfigReadResult result;Json first,second;result.primary=inspectConfigFile(paths.read,&first);result.alternate=inspectConfigFile(paths.alternate,&second);
 bool protectedFile=result.primary==ConfigLoadStatus::Unsupported||result.alternate==ConfigLoadStatus::Unsupported;for(const auto&path:{paths.write,paths.recovery})if(path!=paths.read&&path!=paths.alternate&&inspectConfigFile(path)==ConfigLoadStatus::Unsupported)protectedFile=true;
 if(result.primary==ConfigLoadStatus::Success||result.alternate==ConfigLoadStatus::Success){result.usedAlternate=result.primary!=ConfigLoadStatus::Success;Config candidate=config;result.status=candidate.load(result.usedAlternate?second:first,restore);config=std::move(candidate);}
 else result.status=protectedFile?ConfigLoadStatus::Unsupported:result.primary==ConfigLoadStatus::Corrupt||result.alternate==ConfigLoadStatus::Corrupt?ConfigLoadStatus::Corrupt:ConfigLoadStatus::Missing;
 if(protectedFile)config.settingsWritable=false;
 return result;
}

std::vector<unsigned char> readBytes(const fs::path&p,size_t limit){std::ifstream f(p,std::ios::binary|std::ios::ate);if(!f)throw std::runtime_error(tr(TextId::S183));auto size=f.tellg();if(size<0||static_cast<uint64_t>(size)>limit)throw std::runtime_error(tr(TextId::S184));std::vector<unsigned char> b(static_cast<size_t>(size));f.seekg(0);if(!b.empty()&&!f.read(reinterpret_cast<char*>(b.data()),std::streamsize(b.size())))throw std::runtime_error(tr(TextId::S185));return b;}
std::string readText(const fs::path&p,size_t limit){auto b=readBytes(p,limit);return std::string(b.begin(),b.end());}
void atomicWrite(const fs::path&p,const void*data,size_t size){fs::create_directories(p.parent_path());auto temp=p;temp+=L".tmp-"+wide(randomId());HANDLE h=CreateFileW(temp.c_str(),GENERIC_WRITE,0,nullptr,CREATE_NEW,FILE_ATTRIBUTE_NORMAL,nullptr);if(h==INVALID_HANDLE_VALUE)throw std::runtime_error(tr(TextId::S186));DWORD done=0;bool ok=size<=MAXDWORD&&WriteFile(h,data,DWORD(size),&done,nullptr)&&done==size&&FlushFileBuffers(h);CloseHandle(h);if(!ok||!MoveFileExW(temp.c_str(),p.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){DeleteFileW(temp.c_str());throw std::runtime_error(tr(TextId::S187));}}
void saveConfig(const fs::path&p,const Config&c,const fs::path&recovery){if(!c.settingsWritable)throw std::runtime_error(tr(TextId::SettingsProtected));for(const auto&destination:{p,recovery})if(!destination.empty()&&fs::exists(destination)){auto bytes=readText(destination);ConfigLoadStatus status=ConfigLoadStatus::Corrupt;try{status=configStatus(Json::parse(bytes));}catch(const std::exception&){}if(status==ConfigLoadStatus::Unsupported)throw std::runtime_error(tr(TextId::SettingsProtected));}auto data=c.json().dump();if(data.size()>1024*1024)throw std::runtime_error(tr(TextId::DialogueCapacity));writeText(p,data);if(!recovery.empty()&&recovery.lexically_normal()!=p.lexically_normal()){rejectReparse(recovery);writeText(recovery,data);}}
static std::vector<unsigned char> hash(const std::vector<unsigned char>&data){BCRYPT_ALG_HANDLE alg=nullptr;BCRYPT_HASH_HANDLE h=nullptr;std::vector<unsigned char> result(32);if(BCryptOpenAlgorithmProvider(&alg,BCRYPT_SHA256_ALGORITHM,nullptr,0)<0)throw std::runtime_error(tr(TextId::S192));NTSTATUS s=BCryptCreateHash(alg,&h,nullptr,0,nullptr,0,0);if(s>=0)s=BCryptHashData(h,const_cast<PUCHAR>(data.data()),ULONG(data.size()),0);if(s>=0)s=BCryptFinishHash(h,result.data(),32,0);if(h)BCryptDestroyHash(h);BCryptCloseAlgorithmProvider(alg,0);if(s<0)throw std::runtime_error(tr(TextId::S193));return result;}
std::string sha256(const std::vector<unsigned char>&data){auto b=hash(data);const char*h="0123456789abcdef";std::string s;for(auto c:b){s+=h[c>>4];s+=h[c&15];}return s;}
}
