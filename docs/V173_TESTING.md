# v1.7.3 Compact Preview 驗收

基準為最新main `4bf76a6f10d1cec0b6589ff63b99a0de54fe0ace`，已含v1.7.2獨立字體、PNG圖示／向量備援、九項選單及置頂切換。版本唯一來源CMake 1.7.3，MSIX衍生1.7.3.0；不重新命名v172測試或歷史文件。保留原37項Windows CTest名稱、冷啟動／八頁暖機／20輪GDI／USER壓力及+8上限。

## 變更與回歸

- 使用已完成的Compact Preview實作：量測裝飾raster及全動畫alpha聯集，8 DIP自然間距，整組XY置中。一般Home／Appearance232 DIP預覽／260 DIP卡片。
- 隱藏裝飾移除block與多餘gap；右側控制項最低高度Home208／Appearance166／Custom220 DIP仍保留，避免控制項溢出。
- 長文字優先增高可捲動展示空間，再對整組進行fit。文字來源raster依自己的字號與DPI，不能含petScale；展示不改正式設定或草稿數值。
- 現有v172可攜式測試31,426斷言：6倍率50/75/100/150/200/300、6DPI96/120/144/192/288/384、4字號10/14/18/24、24樣式、三語長短文字與多行台詞；新增矩陣驗證3種alpha輪廓、4種裝飾顯隱、containment／置中／間距／長文字空間增長。無固定.75或底部偏移斷言。
- v172原生測試驗證真實GDI+文字／外框度量、字號與cache identity不隨展示fit改變；v171原生測試驗證Home／Appearance／Custom／Dialogue四頁控制項布局、隱藏、長文與取消不改正式資料。
- 適用版本驗證更新1.7.3；沿用Git文字正規化與binary精確SHA。新增來源守衛：新Patch名稱／完整新基準，全部246hash與Identity不變。

## 實際執行與待驗證

交付根目錄VERIFICATION.md與test-output提供本次重新執行的CTest22項、UBSan、Windows x64交叉物件編譯、LF／CRLF完整APPLY與402/403檔集合比對之實際結果。交叉編譯不能代替原生Windows測試。

待Windows2022／2025 MSVC Release x64執行全部37項CTest、真實GDI／USER／HANDLE數量、PE防護及MakeAppx／WACK／provenance。待Windows11截圖：四頁、深淺色／高對比、6DPI／跨螢幕、50–300%、隱藏裝飾、24樣式、三語短長名稱／多行台詞、resize／scroll／apply後焦點／捲動及草稿。不得宣稱尚未執行的原生項目通過。

極端長文仍受2048 DIP／4MP有界raster安全限制，可能安全縮字，不改保存值。窄欄寬度為展示的硬限制。保留寵物像素清晰、動畫速度／快取／資源生命週期；不增加timer。
