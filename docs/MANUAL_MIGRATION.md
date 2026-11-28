# 從 Portable 遷移至 Microsoft Store Edition

適用 1.6.0；1.5.5 以前的更新交易復原說明請查對應歷史 Tag，不適用於商店版。商店版不讀取或執行 DPJ3 日誌、舊更新器、信任金鑰或交易備份。

1. 正常結束所有舊版 DesktopPet，保留原資料夾的完整備份。不要刪除或清空設定、素材、更新失敗備份。
2. 首次啟動且無商店版 `profile` 時，優先檢查未經套件重新導向的 LocalAppData/DesktopPet/config.json。該來源不存在時，三語對話可選擇 Portable 資料夾（必須含 config.json）；選「否」才建立全新設定。取消資料夾選擇會停止此次啟動。
3. 若 portable 設定與 LocalAppData 復原副本不一致，請先在舊版確認哪份正確，關閉後再匯入。自訂素材先找所選來源的 custom-pets，再找已知舊 LocalAppData/custom-pets；不掃描其他磁碟。
4. 舊版 singleton mutex 的存在會阻止匯入，匯入期間持有該 mutex，避免新啟動的舊版同時寫入。來源設定另在提交前逐位元組複查。其他不遵守此 mutex 的編輯器仍可能造成衝突；檢查失敗會停止，不會強制結束任何程序。
5. 設定必須符合支援的 schema；未知 schema 或不完整／損壞資料會停止，來源及商店目的皆不覆寫。可先以相容舊版正常開啟、保存後再試。不要修改 schema 數字冒充遷移。
6. 只複製三組設定實際參照的七類素材，檔名須為 SHA-256 加 PNG／GIF 副檔名；內容雜湊、容量、尺寸、幀數、解碼記憶體皆驗證。拒絕 reparse point、hardlink 與非普通檔案。未參照的素材、EXE、更新器、日誌、金鑰、信任狀態一律不複製。
7. 所有資料先寫入 LocalFolder 的 GUID 暫存子目錄，完成後以不覆寫的同卷目錄 rename 發布為 profile，並初始化 config.recovery.json。原資料只讀。匯入途中失敗不發布部分 profile；斷電可能留下未發布的 `.migration-<GUID>`，保留並人工核對，不會拿來當有效設定，也不自動遞迴刪除。
8. 已存在的商店 profile **絕不重新匯入／覆蓋**。若要重試首次遷移，先正常結束商店版並備份整個現有 profile；由您自行移到別處保留，不能讓新舊實例同時操作資料。

名稱、三語台詞、素材標籤、三個計時器與個人化欄位沿用原有 schema1 遷移。舊自建更新偏好已不再使用。舊 startup 設定只遷移為停用，須重新明確啟用商店 StartupTask；舊版 HKCU Run 項目不會被程式刪除，可由您在 Windows 設定中自行管理。

商店資料使用 Windows ApplicationData.Current.LocalFolder/profile，不能把安裝目錄或寫死的 Packages 路徑當資料位置。更新正常保留資料；卸載或重設可能清除它，請事先備份。復原時保留 config.json、config.recovery.json 及 custom-pets 整體，不單獨換其中一份。
