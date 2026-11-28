> 歷史紀錄：適用文中所列舊版，原始結果未改寫。1.6.0 Store Edition 的現況、移除測試與待驗證項目請見 [STORE_TESTING.md](STORE_TESTING.md)；歷史更新器步驟不可用於商店版。

# v1.5.5 穩定性修正與驗證

## 基準

本次重新 clone GitHub main，fetch 後 HEAD=origin/main=`207255b0920e47e61e4bd81b9dd3bfb28c4cf594`，初始工作區乾淨。已讀 AGENTS.md／RELEASE.md；保留 v1.5.4 名牌與 Windows Server 2022 真實 OS build capability gate，不用舊審查工作區／ZIP 當基準。

## 各項修正

| 審查編號 | 修改前 → 修改後 |
|---|---|
| A-02 | future schema load 靜默 return、readConfig 誤判成功 → ConfigLoadStatus 分辨 Success／Corrupt／Missing／Unsupported，原資料不變；runtime sticky settingsWritable 不序列化。readConfig 記錄主／備來源狀態，可讀相容備份，但任一候選／保存位置不支援即禁止本工作階段保存。saveConfig 在寫任何一份前預查主檔／recovery，不能由全新 Config 繞過。原子寫入及 portable／LocalAppData 選擇保留。 |
| A-01 | bootstrap launch recover 後直接 return → UpdateHandoff 同一受限 inherited parent／ready／cancel handles；驗 PID／creation／檔案 identity，驗 DPJ3 與 Updater before/after hash，ready 後父程式退出，子程式用 kernel handle 等真正結束。60 秒 ready／90 秒退出上限；取消／逾時不授權復原。正常 --handoff 參數與信任／交易格式不變。 |
| A-03 | Form WM_QUIT／GetMessage失敗可留下 HWND → show scope 及 destructor 清理；子控制建立檢查、OS callback 例外留存後回到 C++ stack 重拋，銷毀視窗／subclass／user data，再刪 font；保留 WM_QUIT 與 owner 原本 enable 狀態，支援重入防護。 |
| B-01 | 每次集中編輯器捲動建 font／量 help／WM_SETFONT → font 按 DPI／language／face 更新，WM_FONTCHANGE 失效；help 按 width／font／language／ID 快取；WM_GETFONT 相同時不重設。保留 batch positioning、viewport、捲軸拖曳、完整必要重畫。 |
| B-03 | readBytes 副本一直留到解碼完成 → 複製 HGLOBAL 後 swap 釋放 vector，IStream 仍活到 Image 銷毀後才釋放，未改解碼器／限制／採樣。 |
| C-01/C-02 | 重新確認引用後移除 src/pet.rc、src/app.manifest 及 settingsPath 宣告／定義；保留 .in/generated、全部 configPaths／遷移與舊欄位。 |
| D-01/D-02/D-04 | image_core 直接 include i18n，ocean 可獨立 include；修正有界數值轉換及局部變數遮蔽；更新資源／手動明文日誌／信任收據清理次序與歷史文件界線。 |

正常／舊設定 schema=1（含未記 schema 的舊物件）保持相容；schema=2/99/0/-1 是不支援，不降級保存。非物件、非數值／非整數 schema 是損壞，不把它當作正常 schema；讀取 JSON null 檔是損壞，只有不存在路徑才是 Missing。未知 schema 的 session 可操作但變更不保存，安裝更新前保存同樣拒絕，啟動提示三語說明；請保留原檔並使用相容版本，不修改 schema 數字。

保護閘門涵蓋 App.persist、正常退出、更新前兩處 saveConfig 及其他共用 saveConfig 呼叫。runtime保護旗標會隨Config副本保留，相容load也不自行解除；重啟重新檢查檔案。這不是跨兩份檔案的原子交易，也沒有宣稱解決暫緩的惡意併發／reparse Q-04。

舊 --recover target 保留供舊客戶端／人工相容，不能取代新 bootstrap 的握手；尚未更新的舊 bootstrap 仍有原本的競態界線。DPJ3、transaction.cpp／transaction_logic、trust、ECDSA／SHA、ZIP與更新包格式不變，沒有測試用驗證略過入口。

## 實際執行

Linux GCC 14.2.0，C++17，-O2 -Wall -Wextra -Werror -pedantic，全新編譯執行：

| 測試 | 結果 |
|---|---|
| core_tests | PASS: 5159410 checks; JSON/config/timers/alarm/semver/sprites/spring/ZIP |
| v150_tests | PASS: 6535 v1.5 dialogue migration/routing, translation, timer and calendar checks |
| v151_tests | PASS: 2414 v1.5.1 checks; 22+3 independent names/migration, localization, editor layout, nameplate placement and scale boundaries |
| v152_tests | PASS: 11689 v1.5.2 checks; opacity, independent timers/queue/migration, all-state dialogue drafts, action isolation and monitor classification |
| v153_tests | PASS: 100126 v1.5.3 checks; popup lifecycle/guards, continued animation, prior CI registration and monitor classification |
| v153_name_tests | PASS: 579 v1.5.3 name checks; all 22+3 names, restart/update, language/reset, legacy migration and settings-source selection |
| v154_tests | PASS: 56260 v1.5.4 checks; font/DPI/padding/measurement, stable placement, scoped DWM policy and cache/CI preservation |
| v155_tests | PASS 41 v155 schema statuses, sticky protection, old settings/timers and source selection checks |
| security_tests | PASS: 4141 security checks; durable phase/receipt, interruption at every recovery I/O, idempotent rollback/cleanup, corrupt backup and foreign-file refusal |
| renewed_tests | PASS: 1598110 renewed art checks; 16 coats, six distinct poses, 22 combined appearances, native timelines/cache and timer/config compatibility |
| animation_tests | PASS: 11891783 animation checks; native clip routing, exact pixels, transparent margins, bounds, legacy cat poses and cache release |

- 上述檢查次數包含逐像素／參數組合，不等同獨立功能數量。原有斷言全部保留；翻譯 ID 新增於尾端使動態完整性檢查次數稍增。
- 六組 ASan＋UBSan：core／security／v152／v153_name／v155／animation 通過；detect_leaks=0，不宣稱 LeakSanitizer 或 Windows handle／GDI 無洩漏。
- 17 個 portable header 各自單獨 include 編譯全部通過；CMake 新增 object compile targets，不安裝／打包這些測試物件。
- 十一組 portable tests 的額外 -Wshadow／-Wconversion 語意編譯零 warning。未執行 MSVC /W4，不能宣稱 C4456／C4457／C4458／C4244 全清零。
- v152_asset_tests.py、security_tool_tests.py、animation_asset_tests.py、renewed_gif_tests.py 通過：品牌、移除額外疊圖／略過功能、SHA pin／provenance gates、144 個 baseline hashes、70 段GIF的840影格／OCP一致性，以及128段既有陸生GIF。
- 測試用合法 PNG／GIF 在既有 fixture 中加入 ancillary PNG chunk／GIF comment，不改像素：8,387,584／8,387,548 bytes，Pillow RGBA、GIF時序與原始 fixture 一致。這是輸入格式驗證，**尚未執行 Windows GDI+ 的對應測試**。測試檔只在暫存目錄，不是寵物素材，也不納入本增量或 Release。
- 全部237份assets及指定安全／UI／workflow檔比對基準未變；CNG／命令列quote／startup／程序launch等platform後半函式未變。原20項CTest全保留，新增v155_config_protection與v155_native_stability，共22項。
- git diff --check、敏感資料模式掃描與binary-capable Patch實際套用／新增修改刪除逐檔比對於交付前執行，結果見包內 APPLY.md。模式掃描不是絕對無秘密的證明。

## 新增 Windows 測試（已註冊，未執行）

`v155_native_stability` 以 RUN_SERIAL／60秒timeout 註冊，接收實際建置 Updater.exe 路徑。

1. 自訂 ConfigPaths 在隔離暫存目錄測不支援主檔／備檔、相容fallback、sticky session、直接saveConfig preflight、Corrupt／Missing／null、重啟與v153／v154 schema1；比較主檔及recovery原始bytes。
2. 真實子程序使用產品共用 validateUpdateParent／waitForUpdateParent：父程序刻意不退出，短timeout拒絕，journal／backup sentinel保持；另一bootstrap刻意延遲退出，子程序只在父kernel handle signalled後寫成功marker；取消優先。短timeout只在測試exe呼叫共用函式，產品固定90秒未降低。
3. 另把測試bootstrap複製為隔離DesktopPet.exe，以真實Updater.exe執行新的recover-handoff，驗證受限父身分、DPJ3／Updater hash、保持父程序存活時不替換，再取消並確認日誌／備份不變。日誌的假manifest僅用於「取消在替換前」測試，正式驗證沒有略過；若繼續到復原必須照常拒絕假簽章。
4. Form：WM_QUIT保留exit code、GetMessage failure、部分子控制建立失敗、onTab callback exception；owner原本啟用／停用、HWND／font／subclass清理、集中視窗50次scroll自然與強制重畫像素一致，font／help計數不增、GDI bounded、語言失效只建一次font、三分頁一列。
5. 上述接近8MiB PNG／GIF以decodeCustom比對完整PARGB／frame／delay／disposal。沒有改尺寸、幀數或安全上限。

`PET_FORM_TESTING` 只用於這個測試target的故障注入／計數，沒有定義於DesktopPet或Updater，不提供正式產品故障旗標、測試金鑰或信任繞過。

## 容量與性能界線

C-01刪兩個未使用檔32行／1,307 bytes；C-02刪宣告／定義2行／78 bytes，共**34行／1,385 bytes**的明確冗餘。它們原本不在正式資源或可能已被linker剔除，不能換算EXE同量減少。本次新增保護、測試及文件使來源總量淨增加，精確M/A/D及淨差見FILES.txt／APPLY.md。寵物／圖示素材容量變化為0 bytes。

只確認捲動不再建立相同font、解碼不再同時保留一份最多8MiB的輸入vector；沒有Windows CPU、Private Bytes／Working Set／GDI長期曲線或EXE／雙ZIP實測，不宣稱具體節省百分比或性能已達標。

## 待 Windows／實機驗收

本環境無CMake／MSVC／Windows SDK／PowerShell／Wine／MinGW。未編譯Windows EXE、未執行22項完整CTest／GitHub Actions／Test-PE。

- Windows Release／全部22CTest／17header targets、實際PE ASLR／DEP／CFG／GS／static Runtime、SDK巨集及Common Controls。
- 新原生測試全部內容、三語IME、Form正常／異常exit、深淺色捲動無殘影、DPI／多螢幕、視窗resize、長期GDI／USER。
- 原v1.5.4名牌外部陰影／字體／最長名稱與Server2022／Win11 DWM、22+3名稱更新保存、選單Z-order、滑鼠穿透／置頂／全螢幕、拖曳及三計時並行。
- 使用既有可信根及隔離簽署測試包做真正成功復原、信任提交前後中斷、90秒完整production timeout、失敗回滾、實體斷電；本次helper短timeout與真Updater取消不能替代完整簽署安裝驗收。
- 近上限PNG／GIF的Windows GDI+輸出／匯入峰值與更新前後RAM／CPU、EXE／雙ZIP容量。

## 暫緩及安全提醒

依需求保留B-02 render/timer、B-04 About/Update font、Q-01網路取消與timeout、Q-02撤銷策略、Q-03全面資源管理、Q-04 reparse／併發的產品程式不變。

核實Q-01相關既有風險：src/update.cpp忽略停用自動redirect的WinHttpSetOption回傳。若設定失敗仍SendRequest，可能自動跟隨未逐次allowlist的host；尚未重現Windows API失敗。已在SECURITY.md明確記錄，建議後續在安全策略設定失敗時SendRequest前fail closed。本次未修改該檔，不加ignore certificate flags，不改HTTPS／金鑰／驗證或根憑證store。

完整保留最新build.yml、完整SHA pins、provenance／EXE SHA輸出、Test-PE、正式簽署金鑰與回滾。沒有Tag、Release、Commit或重製任何既有素材。
