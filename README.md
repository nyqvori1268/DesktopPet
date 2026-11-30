# DesktopPet - 寵物鐘

DesktopPet 1.7.2 是免費、MIT 開源、完全無聲的原生 Windows 11 x64 桌面寵物。22 款內建外觀、三組自訂 PNG／GIF 寵物、三語介面及台詞、名牌、大小／透明度滑桿、三種並行計時器均保留。無廣告、帳號、遙測或線上翻譯，核心功能離線使用。

自 1.6.0 起，正式發行僅透過 Microsoft Store；GitHub 提供原始碼及問題回報，舊版 Release／Tag 屬歷史發行，不再建立新版 Portable ZIP 或自建更新包。**v1.6.0 已通過認證（依維護者提供資訊）；v1.7.0 已進行 Microsoft Store Package Flight 實機測試；v1.7.1 已正式於 Microsoft Store 發布（維護者提供資訊）；v1.7.2 待驗收。** 可由程式選單「在 Microsoft Store 中查看」開啟產品 `9PJX618SDX76`，下載及更新均由商店處理。

## 1.7.2 獨立文字縮放

桌面右鍵目前為九項；「取消置頂／保持置頂」立即同步寵物、名牌與泡泡，保留位置與焦點。設定中心已開啟時只同步置頂欄位，保留其他草稿；沿用schema2的top欄位保存。

寵物大小50–300%只改變動畫本體；名牌與泡泡各自使用10–24 DIP字體，僅乘Windows DPI比例。外框依各自文字量測、樣式與留白決定，不乘寵物倍率。縮放寵物時重算定位，空間充足時重用文字bitmap；v1.7.1精簡留白、八項選單及介面修正保留。設定仍為schema2，不重設25個寵物的字體或資料。

八頁導覽改用使用者提供的透明PNG動物圖示，固定24 DIP、保留原色，嵌入EXE並一次載入有界快取；失敗時沿用原向量備援。原238素材雜湊不變，新增8檔後共246項。詳見[素材對應及規格](docs/NAVIGATION_ICONS.md)。

## 1.7.1 介面精修

裝飾名牌縮減上下留白；八頁導覽改用貓、狗、兔、龜、鸚鵡、魚、熊貓、狐狸原創線條圖。預覽以全動畫非透明範圍定位，大型預覽沿用可見輪廓計算（1.7.2另以固定展示比例呈現50–300%），七動作預覽會播放草稿 GIF 並捲回觀看位置。細型原生捲軸與有上限的下拉框配合主題；固定底部按鈕列改善縮放重繪；樣式卡片分開縮圖與標題，套用保留頁面、外觀頁籤、焦點與合法捲動位置。

## 1.7.0 設定中心與 RPG 個人化

寵物／通知區右鍵 →「設定中心」，使用主頁、寵物管理、自訂寵物、計時器、台詞、顯示與外觀、一般設定、關於八頁。保留原生 Win32、三語、可縮放視窗、系統／淺色／深色及高對比支援。

名牌與泡泡各十二種免費原創向量樣式，可自由混搭 144 組；每隻寵物獨立保存樣式、顏色、10–24 DIP 字體、20–100% 獨立透明度及一般台詞秒數。新 GIF、名稱、台詞與外觀先預覽草稿，確定／套用才保存；取消不覆寫正式資料。計時器卡片是即時控制，不因取消外觀而回滾。詳見 [個人化說明](docs/APPEARANCE.md) 與 [UI 設計](UI_DESIGN.md)。

設定 schema 1 安全遷移至 2；舊版拒絕較新格式以防降版覆寫，未知格式仍禁止保存。無新圖片套件、無額外外框網路下載，原 238 檔素材／資料雜湊不變。

## 操作

左鍵互動、拖曳及回彈、反覆滑過撫摸。寵物右鍵依序提供快速倒數（5／10／15／30／60 分鐘）、三組自訂寵物、大小、透明度、隱藏、取消置頂／保持置頂、滑鼠穿透、更多設定、結束；穿透之後及結束之前各有分隔線。更多設定開啟八頁設定中心，首次進入主頁；已有視窗則帶至前景並保留草稿。內建寵物、名稱、台詞、七種自訂動作及外觀在設定中心管理。通知區保留更多設定、顯示／隱藏、置頂切換、穿透切換及提醒確認／延後，可恢復被隱藏或穿透的寵物。倒數、循環與鬧鐘可同時運作，提醒排隊、確認及延後均保持獨立。關閉設定視窗及隱藏寵物不停止計時；正常結束程式會停止計時。商店更新要求關閉程式時，已保存的排程可於下次啟動恢復。

## 資料及舊版遷移

商店版使用 Windows `ApplicationData.Current.LocalFolder` 下的 `profile`，不寫入安裝目錄、不硬編碼 WindowsApps／Packages 路徑。設定採原子替換與復原副本；遇到未知 schema 保留原檔、禁止保存。

首次啟動、尚無商店資料時，先檢查未虛擬化的舊版 LocalAppData/DesktopPet；否則可主動選擇含 `config.json` 的 Portable 資料夾。須先正常結束舊版。僅匯入設定與被參照的雜湊命名素材，不匯入執行檔、金鑰、信任狀態或更新交易。來源只讀，目的以完整暫存目錄原子發布；失敗不覆蓋現有商店資料。細節見 [遷移說明](docs/MANUAL_MIGRATION.md)。舊版 HKCU Run 不會被自動刪除；請自行確認是否保留。商店 StartupTask 預設關閉，僅由您主動啟用；Windows 已停用的項目不會自行重啟。

**解除安裝／Windows 重設應用程式可能移除套件本機資料。** 如需保留，先正常結束並備份整個 `profile`（含 custom-pets），勿公開分享個人資料。

## 編譯及封裝

Windows 11 x64／Visual Studio 2022 或更新版、C++ 桌面工具及 Windows SDK、CMake 3.21+、Python 3（僅測試／封裝驗證）。C++20、原生 Win32；靜態 C++ Runtime，無需額外下載 Runtime。

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release --parallel
ctest --test-dir build -C Release --output-on-failure
./tools/Test-PE.ps1
./tools/Package-Store.ps1 -Mode Submission
```

主程式需正確的套件身分執行；直接啟動未封裝 EXE 會停止並提示。原生測試可在未封裝環境獨立執行。v1.7.2 Windows GUI／MSVC／MSIX／WACK 驗證尚待執行，見 [測試清單](docs/V172_TESTING.md)。Submission 產生普通未簽署 MSIX，保留核發 Publisher，由 Partner Center 驗證後交由 Microsoft Store 簽署；本機開發簽署與正式提交分開。不得變更 Publisher 以使用 unsigned marker。

[商店發布流程](docs/RELEASE.md)／[測試及移除項目對照](docs/STORE_TESTING.md)／[安全政策](SECURITY.md)。CI 保留 Server 2022 相容測試，Server 2025 執行封裝並記錄實際測試 kernel 的 MaxVersionTested；這不代表 Windows 11 GUI 或商店認證已通過。

## 隱私及授權

使用者資料只存於本機，不蒐集、傳送、販售個資。程式無自建網路請求；外部 GitHub、隱私政策及商店頁面僅在主動點擊時由系統開啟。

隱私政策：[繁體中文](docs/privacy/zh-TW.md) / [English](docs/privacy/en-US.md) / [日本語](docs/privacy/ja-JP.md)。維護者須先將文件合併至公開 main，確認公開網址可讀，再填入 Partner Center；本次不提交或發布。

程式與專案原創素材採 [MIT](LICENSE)，第三方系統元件見 [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)。自訂匯入素材權利屬原權利人，不會隨套件公開。開發者 Meow；© 2026 Meow。
