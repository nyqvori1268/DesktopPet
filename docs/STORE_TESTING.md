> 以下為 v1.6.0 歷史驗證及測試退休對照。v1.7.0 的新增測試與當前待測項目見 [V170_TESTING.md](V170_TESTING.md)，原歷史結果沒有改寫。

# Microsoft Store Edition 驗證與舊測試對照

基準為 origin/main `db959acd97411c4d5f6f5cff0e23d94a4a961b6c`（1.5.5），含 db959ac 復原 cancellation 真實 handle 修正、b9c021a Common Controls 修正及 207255b Server 2022 DWM 相容處理。新分支不回復這些人工修正；僅復原更新器測試因產品移除而退休。

## CTest 保留及替換

實際基準 CMake 有 **22** 個 add_test（不只是需求所述 20），全部名稱仍保留；新增 store_sources、security_tools、store_native_migration，Windows 完整組共 25 個（前三項 Python 測試需要 Python）。獨立標頭編譯新增 migration_logic，刪除三個已移除的 updater-only 標頭目標。

| 測試 | 保留／替換的實際驗證 |
|---|---|
| core | 保留 JSON／Unicode／限制、schema、設定、鬧鐘／延後、像素／彈性、CRC。退休只供 GitHub 更新的 SemVer／trust chain／ZIP 安裝器案例，因產品已無解析或安裝入口；不是放寬其驗證。對應替代為 Store 固定內容及遷移路徑測試。 |
| security_recovery | 名稱保留，測試內容改為實際 production importProfile 的故障點、原子發布、不覆寫、未知 schema、來源衝突、計時保存與 StartupTask 狀態。舊 recoverTransaction／信任提交／回滾流程已不再進入產品。 |
| windows_native | 保留真實 DLL planting、CNG SHA-256 標準向量、PNG／GIF 精確解碼、原子設定及 UTF-8。退休 ECDSA、更新 ZIP、DPJ3、handoff helper 命令及更新器互通測試；改由 store_native_migration 檢查真實資料鎖／hardlink／SHA／原子發布。 |
| v155_native_stability | 保留未知 schema 位元組不變、相容復原來源、Form 的 WM_QUIT／GetMessage／回呼例外／部分建立失敗清理、自然／完整重繪像素比對、GDI 計數、字型快取及近 8MiB 解碼。只移除 Updater 父程序交接測試；商店更新不再有本產品替換主程式的程序交接。 |
| v151_native_ui | 保留分頁、編輯、名牌及大小滑桿等；移除已無 PetUpdateWindow 的 install/later UI 案例。Store／privacy 路由由 store_sources 驗證；真實連結需人工點擊。 |
| v152_native_ui、v152_brand_sources | 保留動作管理、透明度、台詞、ICON 逐尺寸原始像素；只退休不存在的 Updater EXE／視窗圖示驗證。新增 MSIX 九個 logo 尺寸／PNG CRC 檢查。 |
| 其他既有 15 個 | 保留既有寵物、名稱、三語台詞、並行計時、名牌、DWM／選單、多螢幕分類及素材驗證。產品資料路徑已改 LocalFolder，未封裝測試使用獨立 GUID temp root，避免碰到真實個人資料。 |
| security_tools | 保留 scanner 正反例、ZIP 個資拒絕測試（開發增量包仍使用 ZIP）、Action SHA／最小權限檢查；將「必須 gh release／舊簽署」換成「無 release／Secrets、MSIX provenance」的現行政策。 |
| store_sources | 正式 Identity／Publisher／版本／入口／StartupTask／能力／PNG／內容白名單正反例；確認產品無舊更新入口、網路 API、根憑證及 HKCU Run 寫入。238 個既有素材／資料雜湊不變。使用合成 staging，**不是 SDK MakeAppx／PE 或安裝認證**。 |
| store_native_migration | 真實檔案讀寫、來源 bytes、22+3 資料模型、計時及參照素材、復原副本、schema 拒絕、雜湊錯誤不發布、目錄鎖、hardlink 拒絕及舊版 mutex 並行阻擋。 |

歷史 UPDATE_KEYS／SECURITY_TESTING／Vxxx_TESTING 的數據只代表文中舊版當時執行結果，不改寫成目前版本已通過。無產品測試專用金鑰、故障注入、弱化檢查或自訂測試命令列。

## 本次執行環境

Linux x64，GCC；未提供 MSVC、Windows SDK／MakeAppx、Windows GUI、PowerShell 或 WACK。實際可攜測試、sanitizer、資源雜湊、敏感掃描及 Patch 驗證結果見交付 APPLY.md／VERIFICATION.md。不得把它們稱為 Windows Release 或 MSIX 安裝通過。

## Windows／商店待驗收

- Windows Release 及完整 25 項 CTest（Server 2022／2025）、實際 PE mitigations／靜態 Runtime import。
- MakeAppx schema、pack／unpack／固定白名單及版本檢查；正式 Publisher 完全相符，不含 unsigned marker／測試憑證。
- Partner Center 私人 flight 的安裝／更新／重啟資料保持、套件 LocalFolder 真實路徑及虛擬化；卸載／重設資料提示。
- StartupTask Disabled、Enabled、DisabledByUser、DisabledByPolicy、EnabledByPolicy 真實 OS 行為；預設未啟用，不自動變更舊 HKCU Run。
- 從 v1.5.5 及較早 Portable 的名稱／台詞／七動作／三計時器遷移；舊版同時執行、未知 schema、損壞、檔案鎖定、取消及斷電。模型測試的例外故障點不等於真實斷電實測。
- 全部 22 外觀、3 自訂、三語／IME、名牌無陰影 14px、自適應、拖曳回彈、透明／大小、並行提醒、多螢幕／負座標／DPI、置頂與所有子選單。
- Store／GitHub／privacy 連結只在手動點擊時開啟；普通離線操作無自建網路、完全無聲。
- CPU、Private Bytes、Working Set、GDI/HANDLE 長時間穩定性：本環境未量測，不能宣稱具體效能收益。
- Windows App Certification Kit 與 Partner Center 最終審核；三語公開政策 URL 必須先推送公開後確認。產品仍為草稿。
