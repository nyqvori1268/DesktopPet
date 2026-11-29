# v1.7.0 驗證範圍

基準 `483f81888c03232ab8b5294383d9cae498d850a3`，含 v1.6.0 及 UTF-8、.gitattributes 素材一致性、Windows Server 2025 名牌測試相容修正。

原有 25 個 CTest 名稱全保留，新增 v170_appearance_settings、v170_sources、v170_native_center，共 28 個（Python 可用時）。build.yml、Test-PE、Package-Store、MSIX 身分與內容白名單、素材原檔未修改。

## 已執行與待執行分界

本次執行環境 Linux／GCC，無 CMake、MSVC、Windows SDK、Windows GUI、MakeAppx 或 WACK。可攜測試以 GCC 直接編譯／執行，不能稱為完整 CTest 或 Windows Release。最後結果與 Patch 驗證見交付 VERIFICATION.md、portable.log、extra-tests.log。

## 新增測試

| 測試 | 實際檢查 |
|---|---|
| v170_appearance_settings | 25 個身分與22原ID、144搭配、主題同步不覆蓋配色／alpha、重啟與語言切換、schema1→2、未知3禁寫、上下限與舊版透明合成、DPI／響應式模型、取消草稿、合併不覆蓋運作計時與衝突保護、翻譯完整性。 |
| v170_sources | 八頁及原生生命週期入口、七動作／八台詞、翻譯 ID／列對應、輸入法／快取／原生捲動、MenuLayer guard、無陰影／layered bubble、MSIX／素材政策。來源檢查不能替代真實 GUI。 |
| v170_native_center | Windows GDI+ 繪製24框、3語／96–192DPI、消除配色後比較幾何差異；真實八頁視窗／22卡／七動作控件／台詞語言草稿、調整大小／捲動／取消、反覆開關與 GDI 界限。**當前未執行**，已加入 Windows CI。 |

schema2 現為正式支援格式，既有 v155／security／native migration 的未知版本樣本由2改為3；保留相同位元組不變、保存閘門、recovery 與錯誤路徑斷言。新增 schema1→2 保真測試；不是刪除安全測試或降低要求。

## Windows 人工驗收（全部待測）

- 全部28項 CTest、MSVC Release 警告、Test-PE 的真實 import／ASLR／DEP／CFG／GS／HIGHENTROPYVA。
- 八頁實際控制項布局、最小／最大／Snap、96–384 DPI、多螢幕負座標、Windows深淺／高對比、Tab／方向鍵／Enter／Esc、中文日文 IME。
- 自訂三槽七動作匯入／失敗／替換／移除／取消，待機必要條件，無動作顯示空狀態，素材幀率與透明不變。
- 八狀態三語台詞長文、每行抽選、原語回退、切語／切頁草稿、字數邊界與姓名12等效單位。
- 全24框、最短／最長名稱、10–24DIP、50–300%寵物／DPI、20–100%各透明度、外框端點不拉伸／不裁切、無陰影／外部灰暈、泡泡上下尖尾、極端工作區與提醒可見性。
- 三計時器同時執行、睡眠喚醒、提醒佇列、一般泡泡時間不清除待確認提醒；設定中心取消／切頁不停止計時。
- native HMENU 主／子選單、縮圖、選單期間GIF播放與置頂guard、Esc／外點、穿透後通知區恢復、螢幕邊緣。
- 與 v1.6.0 同條件比較 CPU／Working Set／Private Bytes／GDI／HANDLE；反覆開關、切頁、切樣式及長時間播放。Linux模型通過不代表已測Windows效能或無資源洩漏。
- MSIX1.7.0.0 MakeAppx／Identity／內容白名單／SHA／provenance、Store flight 由1.6升級的名稱／GIF／計時／外觀預設、LocalFolder／StartupTask／卸載保留提示、WACK。v1.7.0尚未送審，沒有聲稱認證通過。

保留原有名牌陰影像素測試及 Server2025 場景處理。沒有實際程式截圖，沒有以概念稿冒充 Windows 畫面。
