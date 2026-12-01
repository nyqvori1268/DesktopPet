# DesktopPet - 寵物鐘

DesktopPet 1.7.6 是免費、MIT 開源、完全無聲的原生 Windows 11 x64 桌面寵物。22 款內建外觀、三組自訂 PNG／GIF 寵物、三語介面及台詞、名牌、大小／透明度滑桿、三種並行計時器均保留。無廣告、帳號、遙測或線上翻譯，核心功能離線使用。

自 1.6.0 起，正式發行僅透過 Microsoft Store；GitHub 提供原始碼及問題回報，舊版 Release／Tag 屬歷史發行，不再建立新版 Portable ZIP 或自建更新包。**v1.6.0 已通過認證（依維護者提供資訊）；v1.7.0 已進行 Microsoft Store Package Flight 實機測試；v1.7.1 已正式於 Microsoft Store 發布（維護者提供資訊）；v1.7.2 已完成 Commit／Push、MSIX 建置與 Windows 實機測試（維護者提供資訊）；v1.7.3 待驗收。** 可由程式選單「在 Microsoft Store 中查看」開啟產品 `9PJX618SDX76`，下載及更新均由商店處理。

## 1.7.6 計時器與原生介面精修

- 倒數固定 0～23 時、0～59 分／秒，上限23:59:59；舊超長倒數讀取時正規化。循環提醒原有24小時與鬧鐘排程保留。
- 三種計時器採固定680 DIP目標寬度、緊湊版面並適應工作區；一般100% DPI環境完整顯示，實際空間不足時保留捲動。
- 設定中心開啟期間暫時降低桌面寵物群組的實際視窗層級，並維持中心高於寵物／名牌／泡泡；關閉時依目前置頂偏好恢復，不更改保存值或增加置頂輪詢。
- 主頁與外觀滑桿共用原生無刻度樣式、320 DIP目標軌道與68 DIP數值框；寵物大小／透明度調整視窗亦移除多餘刻度，保留滑桿軌道、焦點及鍵盤操作。
- 七動作卡片、待機引導、三槽與GIF預覽、所有提醒與安全防護均保留。產品1.7.6／MSIX1.7.6.0，Windows原生／MSIX仍待驗收。

Countdown now ends at23:59:59. Timer windows use compact fixed-width layouts with work-area fallback. Settings remain above the desktop pet group without changing the saved topmost preference. Shared native sliders keep their tracks and keyboard controls while hiding ticks.

カウントダウンは23:59:59までです。タイマーは固定幅のコンパクトな配置と作業領域のフォールバックを使用します。保存済みの最前面設定を変えず設定画面をペットより上に保ち、共通スライダーの不要な目盛りを非表示にします。

## 1.7.5 自訂寵物動作卡片與匯入引導

- 七動作以四欄固定排列，待機（必填）位於第一格；名稱、示範／實際縮圖及匯入狀態分區顯示。
- 三組自訂寵物獨立管理；每組須先匯入待機，才開放其他六動作的所有匯入入口。
- 選擇未匯入的待機顯示「尚未匯入素材」；只有其他動作且待機未匯入時，才提示先匯入待機。已匯入時顯示素材名稱。
- 移除有相依素材的待機須先確認；預覽沿用原始 GIF 幀序及延遲，保留套用／確定／取消。
- 產品 1.7.5／MSIX 1.7.5.0，Store Identity、schema 2 與 246 項素材不變。發布及驗收見 [發布文件](docs/RELEASE.md)。

Custom action cards now separate action names, labelled examples and import status. Each slot requires idle first; selecting idle itself correctly shows the empty-asset hint. Existing GIF preview, draft handling and dependent-removal confirmation are preserved.

動作カードは名称・見本・読み込み状態を分けて表示します。各枠は待機を先に読み込み、待機そのものには未設定の案内を表示します。GIF プレビュー、下書きと依存素材の削除確認は保持します。

## 1.7.4 提醒及設定中心穩定性

提醒到期時，寵物及泡泡右鍵提供確認、延後5／10／15分鐘或自訂時間；沒有提醒時保留九項精簡選單。循環提醒等使用者確認後才開始完整下一輪，延後只延後當前提醒；日曆鬧鐘仍按原設定排程。三組計時器保持獨立。

設定中心捲動只移動內容區，不重排或重畫左方導覽與底部。寵物卡片、導覽及底部按鈕以完整緩衝繪製；縮放時批次定位避免舊像素拷貝。寵物大小／整體透明度只改草稿，按套用或確定後更新桌面，取消不保存；預覽固定100%大小與100%整體透明度，不再隨這兩組滑桿改變。滑桿上限320 DIP，輸入框緊鄰，窄視窗安全縮小。

本次Windows實機視覺／資源／MSIX尚待驗證，清單見 [V174_TESTING.md](docs/V174_TESTING.md)。

## 1.7.3 緊湊預覽

主頁／外觀一般預覽232 DIP、卡片260 DIP；泡泡、實際寵物輪廓及名牌以8 DIP自然間距整組置中。隱藏裝飾不占位，長文字與大寵物自適應展示空間；自訂寵物、台詞頁使用同一邏輯，下方控制項及捲動範圍同步更新。展示比例不改寫三項獨立大小設定。驗收見 [V173_TESTING.md](docs/V173_TESTING.md)。

## 1.7.2 獨立文字縮放

預覽排版精修：主頁／顯示與外觀一般卡片約260 DIP、預覽約232 DIP；依實際文字框與全動畫可見輪廓組成置中群組，間距8 DIP，隱藏裝飾不占位。長文字先擴展可捲動展示空間，必要時才以整組展示倍率配合寬高，不改寫三項獨立大小設定。自訂寵物與台詞頁共用相同規則。

桌面右鍵目前為九項；「取消置頂／保持置頂」立即同步寵物、名牌與泡泡，保留位置與焦點。設定中心已開啟時只同步置頂欄位，保留其他草稿；沿用schema2的top欄位保存。

寵物大小50–300%只改變動畫本體；名牌與泡泡各自使用10–24 DIP字體，僅乘Windows DPI比例。外框依各自文字量測、樣式與留白決定，不乘寵物倍率。縮放寵物時重算定位，空間充足時重用文字bitmap；v1.7.1精簡留白、八項選單及介面修正保留。設定仍為schema2，不重設25個寵物的字體或資料。

八頁導覽改用使用者提供的透明PNG動物圖示，固定24 DIP、保留原色，嵌入EXE並一次載入有界快取；失敗時沿用原向量備援。原238素材雜湊不變，新增8檔後共246項。詳見[素材對應及規格](docs/NAVIGATION_ICONS.md)。

## 1.7.1 介面精修

裝飾名牌縮減上下留白；八頁導覽改用貓、狗、兔、龜、鸚鵡、魚、熊貓、狐狸原創線條圖。預覽以全動畫非透明範圍定位，大型預覽沿用可見輪廓計算（1.7.3改為依實際尺寸自適應展示50–300%），七動作預覽會播放草稿 GIF 並捲回觀看位置。細型原生捲軸與有上限的下拉框配合主題；固定底部按鈕列改善縮放重繪；樣式卡片分開縮圖與標題，套用保留頁面、外觀頁籤、焦點與合法捲動位置。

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

主程式需正確的套件身分執行；直接啟動未封裝 EXE 會停止並提示。原生測試可在未封裝環境獨立執行。本次v1.7.6 Windows GUI／MSVC／MSIX／WACK 驗證尚待執行，見 [發布及驗收清單](docs/RELEASE.md)；歷史 v1.7.4 清單保留於 docs/V174_TESTING.md。Submission 產生普通未簽署 MSIX，保留核發 Publisher，由 Partner Center 驗證後交由 Microsoft Store 簽署；本機開發簽署與正式提交分開。不得變更 Publisher 以使用 unsigned marker。

[商店發布流程](docs/RELEASE.md)／[測試及移除項目對照](docs/STORE_TESTING.md)／[安全政策](SECURITY.md)。CI 保留 Server 2022 相容測試，Server 2025 執行封裝並記錄實際測試 kernel 的 MaxVersionTested；這不代表 Windows 11 GUI 或商店認證已通過。

## 隱私及授權

使用者資料只存於本機，不蒐集、傳送、販售個資。程式無自建網路請求；外部 GitHub、隱私政策及商店頁面僅在主動點擊時由系統開啟。

隱私政策：[繁體中文](docs/privacy/zh-TW.md) / [English](docs/privacy/en-US.md) / [日本語](docs/privacy/ja-JP.md)。維護者須先將文件合併至公開 main，確認公開網址可讀，再填入 Partner Center；本次不提交或發布。

程式與專案原創素材採 [MIT](LICENSE)，第三方系統元件見 [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)。自訂匯入素材權利屬原權利人，不會隨套件公開。開發者 Meow；© 2026 Meow。


### 自訂寵物動作卡片 / Custom action cards / カスタム動作カード

七種動作固定依序為待機（必填）、眨眼、睡覺、撒嬌、生氣、愛心、提醒，採四欄排列。未匯入的卡片顯示內建角色的靜態示範，並標示「示範・尚未匯入」；匯入後顯示實際素材縮圖。「預覽」仍播放所選 GIF 的原始幀序及延遲。每組槽位必須先匯入待機，才開放其他六種動作。移除待機且有其他素材時，確認後才會一併清除該組七種動作的草稿參照，名稱及台詞保留；「取消」不會寫入正式設定或刪除使用者素材檔案。

The four-column cards keep the stable order: Idle (required), Blink, Sleep, Happy, Angry, Heart, Reminder. Empty cards display clearly labelled static examples from built-in artwork; imported cards display the actual asset. Preview plays the selected GIF with its original timing. Each slot requires idle before other imports. Removing idle asks before clearing that slot's dependent draft references; names and dialogue are retained. Cancel leaves saved settings and artwork untouched.

4列のカードは待機（必須）、まばたき、睡眠、甘え、怒り、ハート、通知の順です。未設定のカードには内蔵キャラクターの静止見本を明示し、設定済みの場合は実際の素材を表示します。プレビューは元の GIF の順序と速度で再生します。各枠で待機を先に読み込みます。ほかの素材がある待機を削除する場合は、確認後にその枠の素材参照だけを解除し、名前とセリフは保持します。キャンセルでは保存済み設定や素材ファイルを変更しません。
