# 安全政策（Microsoft Store Edition 1.7.0）

## 網路、隱私及平台

產品沒有 HTTP、WinHTTP、GitHub API、自建下載或自動更新執行緒，完全無聲，無遙測、帳號、廣告或資料上傳。只有使用者點擊連結才由 ShellExecute 開啟 Microsoft Store 或瀏覽器。Store／Windows 自行管理其網路與套件更新。三語完整政策位於 docs/privacy。

商店接收具正式 Publisher 的 MSIX 並負責簽署、發行及更新。原本的 Updater、ECDSA 更新簽章、DPAPI／DPJ3 交易、更新專用 SHA、信任鏈及 ZIP 安裝器在 1.6.0 已移除，不再構成目前的產品安全邊界。歷史 Release、Tag、原始碼及私人金鑰／Secrets 不會被此修改刪除。歷史金鑰操作文件只適用舊版。

SHA-256（CNG）仍用於自訂素材的內容定址及遷移驗證。原子寫入、未知 schema 防覆寫、復原副本、自訂輸入安全限制及共用路徑防護保留。DLL 搜尋限制 System32；Release 維持靜態 CRT、ASLR／高熵、DEP、CFG、GS，CI 以 Test-PE 檢查實際產物，未執行時不得宣稱通過。

## 本機資料及遷移

所有使用者資料位於實際 ApplicationData LocalFolder/profile。套件安裝目錄只讀。首次匯入限制已知 LocalAppData 或明確選取的 Portable 來源，不掃描硬碟，不修改來源，不覆寫既有商店資料。以目錄鎖、legacy mutex、內容 SHA、有限解碼、提交前來源重查及原子目錄發布保護資料；失敗保留來源，不執行舊 EXE、交易或金鑰。來源、路徑與有效素材均需可信；這不是對擁有同一使用者完整寫入權限之惡意程序的隔離沙箱。

設定檔未知 schema 時，主檔與復原副本均受保存閘門保護。正常 Store 更新不清除個人資料；卸載／重設可能移除本機資料。StartupTask 預設關閉、只由使用者啟用，尊重 DisabledByUser／DisabledByPolicy；不寫 HKCU Run、不自動刪除舊項目、不建立服務或排程。

## 憑證及 CI

沒有 Windows 根憑證的新增／刪除／修改 API，也沒有為停用 HTTPS 驗證留下的網路入口。開發簽署腳本只使用明確指定且已受信任的憑證，沒有憑證安裝操作，不修改正式 Publisher、不使用 unsigned marker。正式提交檔不含私人金鑰或測試憑證。

CI 外部 Actions 使用既有完整 Commit SHA，預設 contents:read；只有 main provenance job 具 OIDC／attestations:write。沒有 GitHub Release 或 Partner Center 自動提交權限，不讀取歷史更新私鑰。套件採固定白名單，SDK 驗證後解包逐檔比對，輸出 EXE／MSIX SHA-256。人工上傳前核對 workflow、commit、attestation 與雜湊。

## 漏洞及疑似防毒誤判

請透過 GitHub 的私人漏洞回報（若維護者已啟用），或以不含敏感細節的 issue 請維護者提供安全聯絡方式。不要公開私鑰、使用者設定或尚未修補漏洞的可利用細節。

防毒／Smart App Control 警示請附版本、SHA-256、正式下載來源、Windows 版本及偵測名稱；避免附個人資料。單一警示不能證明惡意，也不能證明誤判。可交由 Microsoft／偵測廠商依其官方流程分析；不要關閉防護、加入不明根憑證、混淆程式或弱化驗證。歷史測試紀錄保持原貌，不代表本次 Windows／商店驗收已完成。

## 1.7.0 個人化資料

新增外觀只保存在既有 LocalFolder profile，無遙測或新增網路請求。25 個穩定身分各自存放有限樣式 ID、RGB、字體、透明度與秒數；不接受程式碼、URL 或任意檔案路徑作為樣式。schema1 明確遷移至2，未知schema3以上仍禁止保存；v1.6.0 只接受1，因此不會覆寫新格式。

設定中心合併只套用實際編輯欄位，不用舊快照覆蓋當前計時／位置；衝突保留正式資料並提示。匯入動作沿用既有容量、幀數、記憶體、解碼與內容 SHA 驗證，新資料先暫存，取消不更動正式設定引用；清理只刪除本次記錄的暫存檔及空目錄，不清空任意資料夾。完整 UI／DPI／GDI 及 Store 升級仍需 Windows 驗證。
