# 1.6.0 起的 Microsoft Store 發行

v1.6.0 已通過認證（維護者提供資訊）；v1.7.0 已進行 Package Flight 測試，v1.7.1 已於商店正式發布（維護者提供），v1.7.2 已完成 MSIX 建置與 Windows 實測（維護者提供資訊）；v1.7.3 待驗收。此文件是操作流程，**不是已上架、封裝成功或通過認證的聲明**。歷史 Portable Release／Tag 保留於 GitHub，不修改其金鑰、Secrets、Variables 或資產。

## 身分與版本

唯一身分來源為 `store/identity.json`：

| 項目 | 值 |
|---|---|
| DisplayName | DesktopPet - 寵物鐘 |
| Identity Name | nyqvori1268.DesktopPet- |
| Publisher | CN=BC373215-0379-4233-BD59-678E1F73334B |
| PublisherDisplayName | nyqvori1268 |
| Package Family | nyqvori1268.DesktopPet-_hv0fb76ej9ykc |
| Store ID | 9PJX618SDX76 |

Identity 尾端連字號不可移除。產品版本只有 CMake 的 `project(... VERSION ...)` 一個來源；RC、關於介面使用生成的 build_config；MSIX 由產品版附加 `.0`，本次 `1.7.6.0`，x64。不得使用特殊 unsigned marker 修改 Publisher。

## 建置及驗證

1. 在可信 Windows 工作站／CI 上取得審查過的 commit，安裝 Visual Studio C++ 桌面工作負載及 Windows SDK。CMake 3.21+、Python 3 是開發工具，不是產品 Runtime。
2. `cmake -S . -B build -A x64`、`cmake --build build --config Release --parallel`。
3. `ctest --test-dir build -C Release --output-on-failure`、`./tools/Test-PE.ps1`。保留 `/MT`、ASLR、DEP、CFG、GS 及 System32 DLL 政策。審閱 EXE SHA-256。
4. `./tools/Package-Store.ps1 -Mode Submission`。腳本重新執行 CTest、PE 與敏感資料檢查，以 Windows SDK MakeAppx 正常驗證／封裝／解包，再驗證身分、版本、能力、固定內容白名單與逐檔雜湊。遇錯即停，不使用 `/nv`。
5. MinVersion 固定 `10.0.22000.0`（Windows 11）。MaxVersionTested 取執行這批測試的實際 OS kernel，未提供第四段時為 `.0`；低於最低版禁止打包。CI 的 Server 2022 只驗證相容性；Server 2025 負責封裝。Server 測試不代表 Windows 11 GUI／DWM／多螢幕或商店認證。
6. 產物為 `dist/DesktopPet-1.7.6.0-submission.msix` 及 `.sha256`，無 Portable ZIP、Updater、測試 EXE、使用者資料或來源圖集。隨附 Runtime 為靜態 C++ CRT，Windows 系統元件由 OS 提供。

腳本使用新建的 GUID 暫存目錄，不遞迴刪除任何任意資料夾；成功及失敗均輸出／保留其位置供檢查，確認後只刪除這些明確路徑。該目錄沒有使用者設定。

## 本機開發測試與商店提交分開

Submission 是具有正式 Identity／Publisher 的普通**未簽署** MSIX，不供直接安裝，不攜帶測試憑證，交由商店驗證及重新簽署。

本機開發模式 `./tools/Package-Store.ps1 -Mode Development -CertificateThumbprint <既有憑證指紋>` 僅使用已由開發者合法取得、主體符合正式 Publisher、在該測試機已受信任的簽署憑證；腳本執行 SignTool 簽署／驗證，不生成、不匯入或安裝任何憑證，不修改根憑證。輸出檔名明確含 `development`，**不得上傳該檔作正式提交**。沒有合適憑證時，使用 Partner Center 私人 flight 測試 Store 簽署的套件。不要停用 Windows 安全機制。

## Partner Center 手動上傳

1. 在產品 `9PJX618SDX76` 建立新的 submission，核對上述保留身分及版本遞增。
2. 從成功的 main CI 下載 `DesktopPet-Store-submission` Artifact；核對 SHA-256 與 workflow 對應 commit。若 repo 可產生 attestations，使用 `gh attestation verify <msix> --repo nyqvori1268/DesktopPet --signer-workflow nyqvori1268/DesktopPet/.github/workflows/build.yml --source-ref refs/heads/main --source-digest <該 commit> --deny-self-hosted-runners`。
3. 上傳 `*-submission.msix`（不是 development，不是增量原始碼 ZIP），等待 Partner Center 套件驗證。Store 負責正式簽章；不要另行使用歷史 ECDSA 更新金鑰。
4. `runFullTrust` 是唯一 restricted capability，用於原生 Win32 桌面寵物、通知區與透明視窗；無管理員、服務、驅動、排程、遙測或自建更新。依審查要求如實說明用途。
5. 先合併並公開三語政策，檢查 `https://github.com/nyqvori1268/DesktopPet/blob/main/docs/privacy/zh-TW.md`（英文／日文對應檔案）可匿名存取。再填入商店隱私政策欄位。不可在網址尚未公開時假稱已完成。
6. 在 Windows 11 x64 以 Store 簽署測試 flight 驗證安裝、StartupTask、卸載、資料遷移及從前一套件升級。執行 Windows App Certification Kit，修復真實問題後再提交認證及選擇公開時間。

CI 僅 build/test/pack/upload Artifact/provenance，不建 GitHub Release、不呼叫 Partner Center、不持有 Partner Center 私鑰。main push 才核發 provenance；PR Artifact 不視為正式發行來源。歷史 Secrets 不讀取、不刪除。

## 官方參考

- [MakeAppx](https://learn.microsoft.com/windows/uwp/packaging/create-app-package-with-makeappx-tool)
- [Store 套件上傳](https://learn.microsoft.com/windows/apps/publish/publish-your-app/msix/upload-app-packages)
- [StartupTask](https://learn.microsoft.com/uwp/api/windows.applicationmodel.startuptask)
- [桌面封裝延伸](https://learn.microsoft.com/windows/apps/desktop/modernize/desktop-to-uwp-extensions)


## 1.7.5 自訂寵物卡片發布驗收

本次合併既有卡片改善及待機提示修正，無新增素材或設定欄位。產品 1.7.5，MSIX 1.7.5.0；包名由 CMake 版本產生。保留歷史 v174／v172 測試名稱及文件。

1. Windows Server 2022／2025 Release x64 執行完整 37 項 CTest，包括七動作真實計時器四幀順序循環、冷啟動／八頁暖機／20輪壓力與原有資源上限。禁止放寬動畫或 +8 限制。
2. 三語、深淺色／高對比、96～384 DPI 與最小／最大視窗檢查七卡四欄順序、名稱、示範及狀態不重疊，捲動及縮放無閃爍／撕裂。
3. 三槽分別驗證：待機未匯入時選待機顯示空素材、可匯入；選其他六動作則提示待機必填並停用所有匯入入口。匯入待機後，其他空動作顯示空素材；匯入動作後顯示實際名稱，預覽依真實 GIF 延遲播放。
4. 移除待機的相依確認 Yes／No、移除選用動作回復示範、三槽切換、套用保存／取消不寫入與重新啟動持久化皆須驗收。
5. 執行原有 PE 安全防護、素材及敏感資料檢查、MakeAppx、SHA-256、Provenance 與 MSIX 安裝／升級驗收，確認正式 Store Identity、LocalFolder、schema2、246項素材不變。

Linux CTest、交叉編譯及 Patch 套用驗證不能替代上述原生測試；未實際執行的項目必須明確列為待驗證。版本升級本身不代表已完成 Windows 原生／MSIX 驗收。


## 1.7.6 計時器與介面實機驗收

產品1.7.6／MSIX1.7.6.0。1366×768與1920×1080、100%／125%／150%／200% DPI及多螢幕工作區：確認三種計時器固定寬度與完整欄位、底部按鈕；空間不足時可捲至全部內容。倒數23:59:59、23↔0、59↔0、手動非法值、快速時間與舊資料正規化皆須驗收。

設定中心開關、正在顯示名牌／提醒泡泡、置頂開／關、外部置頂切換與全螢幕隱藏均須驗收；不應改使用者保存值、移動寵物、重啟動畫或搶奪其他程式焦點。主頁／外觀／大小透明度視窗確認無額外滑桿刻度，軌道、控制點、焦點與鍵盤可用，主頁／外觀軌道及數值框不隨寬視窗拉長。

保留Windows2022／2025全37 CTest、真實WM_TIMER七動作四幀順序循環、原生批次定位備援及完整20輪壓力／原資源上限；再執行原有PE／MSIX／資料升級／Store Identity驗收。Linux及交叉編譯不代表Windows原生通過。
