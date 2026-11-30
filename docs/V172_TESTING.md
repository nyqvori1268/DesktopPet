# v1.7.2 獨立字體驗證

基準dba2681fe01abaf2a95457781300fe1d0aa1633e。原31個CTest名稱保留，新增v172_sources、v172_independent_text、v172_apply_normalization（偵測到PowerShell時）、v172_native_text_scaling（Windows）、v172_navigation_sources、v172_native_navigation（Windows），Windows+Python+PowerShell共37項。本環境Linux具備PowerShell7.4.6，執行22項。

## 行為斷言調整

v154可攜／原生、v151原生、v170／v171可攜式測試的nameplateMetrics改為不接受pet scale的API；v154原「50%至少10 DIP、font隨pet scale單調成長」改為「所有倍率保持設定DIP與DPI結果」。v171裝飾測試的有效density改為實際DPI。保留全部名稱限制、量測、置中、無陰影、穿透、定位、資源與CI登錄斷言；不是刪除安全或降低壓力次數。v170_windows_tests.cpp原檔不變；v171_windows_tests.cpp僅追加九項選單與置頂同步驗證，原21輪及所有資源門檻完整保留。

## 新測試

- v172_independent_text：6倍率×6DPI×4字號×12樣式；名牌font/padding/frame invariant、泡泡insets、繁中／英文／日文短長合法名稱、負座標工作區安全定位、preview本體倍率、25份外觀設定schema2保存載入與schema1升級、不改即時計時狀態。
- v172_native_text_scaling：以真實GDI+量測及Nameplate/BubbleRenderer產生raster，1728個三語／6DPI／4字號／12組樣式／短長名稱與多行台詞案例，每例再變6倍率；檢查實際font、尺寸、HBITMAP及raster生成次數不變。再20次析構GDI/USER+8檢查。測試存取欄位只在PET_TEXT_SCALING_TESTING編譯，正式程式無此欄位。
- v172_apply_normalization：執行實際Apply-Increment.ps1，LF與合法CRLF可通過；binary換行改動、-text差異、內容／空白／BOM／CR-only／自訂clean filter／錯誤text屬性皆拒絕，恢復合法狀態再通過。沒有以去掉所有換行後的雜湊放行。
- v172_sources：無scale raster key、DPI-only helper、主程式conditional invalidation、fixed showcase與238素材hash、既有21輪與+8門檻、嚴格腳本驗證。

## Windows待驗收（不得用交叉物件編譯代替）

- Windows2022／2025 Release x64全37項CTest、原冷啟動／八頁暖機／20輪GDI/USER門檻及新raster測試實際執行。
- 實際Windows11桌面／設定中心：50/75/100/150/200/300%，font10/14/18/24 DIP，DPI96/120/144/192/288/384，12名牌與12泡泡，三語短長名稱／多行台詞。空間足夠時文字與框寬高完全不隨寵物變；僅本體與定位改變。
- 跨螢幕DPI、負座標、上下左右邊緣、最大本體及極小工作區：名牌／泡泡不重疊本體、尖尾正確、備援不寫回字號、無裁切、無陰影／灰暈或裝飾拉伸。
- 八頁預覽套用／取消／確定／捲動與草稿保留；改名牌字體只改名牌、改泡泡字體只改泡泡；25身分資料／自訂GIF／提醒／穿透未受影響。
- Windows PowerShell5.1與GitHub Desktop內建Git之完整APPLY.ps1流程與LF/CRLF；LinuxPowerShell7測試不代表Windows5.1已通過。
- 1.6.0／1.7.0／1.7.1實際MSIX升級、LocalFolder、未知schema／recovery；PE安全、MakeAppx、內容白名單、WACK及provenance。預定產物DesktopPet-1.7.2.0-submission.msix。

極端工作區不足仍沿用原先安全備援：名牌／泡泡可縮字或無安全位置時隱藏，不修改保存字號；無法同時強制完整原字號與容納任意小工作區。這個例外取決於真實可用空間，不由寵物倍率直接設定字號。

## 追加 PNG 導覽測試

v172_navigation_sources以標準函式庫檢查8張原PNG的CRC、RGBA96×96、alpha／有效範圍、實際解碼像素無重複、固定ID／資源／hash、cache與fallback原碼、封裝兩階段檢查。v172_apply_normalization另以真正home.png做二進位換行損壞負測試，現共11個PowerShell案例。

v172_native_navigation對實際DesktopPet.exe核對8個嵌入資源SHA256，GDI+載入／透明背景、6DPI、淺深與高對比背景合成、100輪paint/page不重複解碼、壞圖／缺圖向量備援、21輪cache生命週期與GDI/USER+8。既有SettingsCenter八頁與反覆開關測試亦改由PNG主要路徑執行，壓力測試檔案及門檻未變。Windows GUI仍待檢查三語標題不重疊、跨DPI、hover/selected/focus、原色與透明邊緣；Package-Store的真正MakeAppx及解包資源檢查未在Linux執行。

## 追加置頂切換（九項選單）

沿用Top命令ID及schema2 top欄位；第6項依c.top顯示指定三語取消／保持置頂，第7項穿透，第8項更多設定，第9項結束；分隔線在更多設定前後。通知區保留恢復／解除穿透並增加同一Top入口。

v172_independent_text新增精確三語文字、全部bool狀態的置頂草稿rebase與merge、即時計時／穿透／位置不被舊草稿覆蓋、重新載入保存狀態。v171_native_refinement（既有原生設定中心CTest）native fixture新增三個真實HWND的雙向band／相對Z-order／位置／前景不變、每狀態反覆MenuLayer回復、實際穿透style／HTTRANSPARENT、atomic primary/recovery保存與20輪GDI/USER+8；設定中心外部top同步不重建控制項、保留其他草稿與運作計時。既有八項選單測試改成九項與11個原生menu rows（含兩線），其他子選單／名稱／空槽／原20輪斷言保留。CTest總數仍37。

Windows待驗收：真實桌面右鍵立即切換三窗、已有設定中心的草稿同步、前景hook與全螢幕／多螢幕／穿透系統匣恢復、選單Esc／外部關閉／反覆重開、升級與重新啟動保存。Linux可攜式及交叉編譯不能代替這些實機結果。
