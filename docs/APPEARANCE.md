# 名牌、泡泡與個人化

從寵物／通知區右鍵開啟「設定中心」，至「顯示與外觀」選擇名牌或泡泡，再點選十二張樣式卡。每個寵物獨立保存；目前主題名稱與設計特徵見根目錄 UI_DESIGN.md。

可改背景／外框／文字顏色，或使用該樣式原配色；字型 10–24 DIP、各自透明度 20–100%，普通台詞顯示 1–30 秒。提醒仍保留至確認，不使用一般台詞秒數自動清除。名稱維持最多 12 等效單位、Unicode／IME，不使用省略號。同步主題只同步樣式，不默改個別配色與透明度。

「套用」保存草稿並繼續編輯，「確定」保存後關閉，「取消」或關閉視窗捨棄未套用的草稿。計時器卡片的操作屬於即時計時控制，不會被取消外觀回滾。未保存草稿與右鍵快速設定衝突時，先保留正式設定並要求重新開啟。

自訂寵物七個動作各有匯入／替換、預覽及移除；待機是其他動作的必要條件。移除待機會停用其他動作編輯但保留它們的素材引用，重新匯入待機可再使用。PNG／GIF 限制與 v1.6.0 相同；素材不進入公開 MSIX。

## 原創素材清單與授權

| 內容 | 來源 | 授權／處理 |
|---|---|---|
| 十二主題的名牌與泡泡（24 種組成） | 本次以 src/decoration.h 的 GDI+ 路徑、幾何圖形與原創配色建立 | 專案 MIT，無外部素材下載或遊戲圖形擷取 |
| 導覽線條圖示 | src/settings_center.h 的簡單原創線條幾何 | 專案 MIT，原生按鈕仍提供文字名稱 |
| 寵物縮圖／預覽 | 既有 238 檔素材／資料基準 | 僅讀取既有圖像；原始 bytes 不變，不重新生成／壓縮 |
| 品牌 | 原本正式橘貓／金色鈴鐺 ICO 及 MSIX logo | 沿用現有素材，不重新設計 |

未使用楓之谷、吉伊卡哇或其他第三方遊戲／角色素材。參考圖不納入套件。本次沒有新增產品 PNG 資源，故原 MSIX 固定內容白名單不需要擴大；向量程式碼編譯進 DesktopPet.exe。測試新增對 24 種向量外框的原生畫素幾何差異檢查（Windows 待執行）。

## 1.7.1 預覽與套用 / Preview / プレビュー

點擊自訂動作卡片「預覽」會在大型預覽區播放目前草稿素材、顯示動作名稱，並將預覽區帶回可見範圍；切頁／關閉停止不必要動畫。單幀 PNG／GIF 保持靜態。其他卡片使用靜態縮圖。正式桌面寵物與計時器不受預覽影響。

名牌裝飾上下 padding 由 14 降至 8 DIP（約 43%）；左右裝飾區維持。十二樣式共用 decoration 幾何與 insets；自1.7.2起桌面裝飾及預覽只使用各螢幕DPI，不再乘寵物倍率，原版簡約桌面名牌保留舊幾何。原圖不變、字型不壓扁、不新增陰影。

Apply keeps the current page, style tab, selected card, logical focus and valid scroll position. More Settings opens Home initially and reuses an existing center without discarding drafts.

「適用」はページ、スタイルタブ、選択、フォーカス、スクロール位置を保持します。「その他の設定」は既存の設定画面と未適用の変更を保持します。

## 1.7.2 獨立大小 / Independent sizes / 独立サイズ

寵物50–300%只影響動畫；名牌與泡泡分別使用自己的10–24 DIP字體。文字像素=使用者DIP字號×螢幕DPI/96，正常情況不受寵物大小影響。樣式外框依文字量測、字型內距與DPI固定裝飾計算，保留上下8 DIP裝飾留白。

寵物縮放後以可見輪廓重新定位名牌／泡泡，尖尾朝向本體。相同文字／樣式／DPI且空間足夠時不重新量測或建立文字bitmap；跨DPI、改文字／樣式、改箭頭或真實工作區不足時才合理更新。極端空間不足仍保留既有縮字／隱藏安全備援，不回寫設定字號。

設定中心先以原設定字號量測並快取泡泡／名牌，取全動畫非透明聯集與固定100%展示尺寸計算本體尺寸（自1.7.4起不跟隨寵物大小草稿）；將可見元件以8 DIP間距排成水平及垂直置中群組。主頁／外觀一般預覽232 DIP、卡片260 DIP，不再固定靠下或固定3/4倍率。長台詞先擴展可捲動高度，必要時才整組配合可用寬高展示，且不重設文字字號或任何保存值。隱藏元件連同相鄰多餘間距移除。右側控制項決定的最小高度仍保留；其他下方卡片、控制項與scroll extent依實際預覽高度重新定位。套用、確定、取消及捲動／草稿機制保留。

Pet size affects only the animation. Each font uses its own configured DIP size and Windows DPI. The measured preview group is centered; adaptive presentation fitting never changes saved values. Existing safe fitting applies only when actual space is insufficient.

ペットサイズはアニメーション本体だけに適用します。名札と吹き出しはそれぞれのDIP設定とDPIに従います。プレビューの固定表示倍率は保存値を変更しません。

極長文字會優先加高預覽卡片，可能需要使用頁面捲動；不以任意截字掩蓋內容。兩個文字raster各受4M像素／2048 DIP高度上限保護，極端輸入仍沿用安全縮字備援。動畫雙緩衝只配置目前可見clip，避免長卡片每幀配置完整畫布。


## 1.7.4 Apply-only pet controls / 適用後のペット設定

設定中心的寵物大小及整體透明度只在套用／確定後更新桌面。預覽維持100%寵物與100%整體透明度；調整滑桿不改預覽幾何、不重建raster、不移動下方卡片。名牌／泡泡各自設定的字號、樣式與alpha預覽保留。兩組控制項寬度上限320 DIP，數字框相鄰，窄視窗依空間縮小，Windows DPI換算保留。

Pet size and overall opacity in Settings Center are applied to the desktop only after Apply/OK. The showcase stays at 100% size and overall opacity; Cancel discards the draft. Each decoration retains its independent appearance preview.

設定センターのペットサイズと全体の不透明度は、適用／OKでデスクトップに反映されます。プレビューは100%表示を保ち、キャンセルすると変更を破棄します。名札と吹き出しの個別設定プレビューは維持します。
