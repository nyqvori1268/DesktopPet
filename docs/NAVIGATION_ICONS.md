# v1.7.2 使用者提供的 PNG 導覽圖示

來源ZIP：DesktopPet_Animal_Icons_96px.zip；SHA256 `4952d22ff8df12a031273f2c9a103ce8f68b9852758deac3991c240307eb00fa`。解壓前已檢查ZIP CRC、相對路徑、無路徑穿越／絕對路徑／symlink、單檔與總解壓容量；只取八個已驗證PNG。原始PNG逐位元組複製並重新命名，沒有重生成、裁切、調色或重新編碼。

八張皆為96×96 PNG、8-bit/channel RGBA（32-bit）、1:1畫布、alpha包含0與255；解碼後像素內容無重複。總89,802 bytes（87.697 KiB），均低於單張20 KiB與總160 KiB目標。有效範圍不是每張80×80；以下依實際alpha>0聯集回報，不為追求目標改圖。

| ID | 原始檔名／動物 | 正式檔名 | 頁面 | bytes | 有效寬×高／左上右下界 |
|---:|---|---|---|---:|---|
| 0 | cat.png／貓咪 | home.png | 主頁 | 12,351 | 78×80／[9, 8, 87, 88] |
| 1 | dog.png／柴犬 | pets.png | 寵物管理 | 12,216 | 78×80／[9, 8, 87, 88] |
| 2 | rabbit.png／兔子 | custom.png | 自訂寵物 | 9,650 | 65×80／[15, 8, 80, 88] |
| 3 | hamster.png／倉鼠 | timer.png | 計時器 | 12,428 | 80×79／[8, 8, 88, 87] |
| 4 | bird.png／小鸚鵡 | dialogue.png | 台詞設定 | 10,063 | 80×75／[8, 10, 88, 85] |
| 5 | goldfish.png／金魚 | appearance.png | 顯示與外觀 | 10,559 | 80×63／[8, 16, 88, 79] |
| 6 | panda.png／熊貓 | settings.png | 一般設定 | 12,593 | 76×80／[10, 8, 86, 88] |
| 7 | penguin.png／企鵝 | about.png | 關於 | 9,942 | 80×74／[8, 11, 88, 85] |

右／下界為exclusive；完整規格、個別SHA256及固定resource ID見NAVIGATION_ICONS.json。

| 正式檔名 | SHA-256（原始位元組） |
|---|---|
| home.png | `b1785b11f08d689abf39462919db1fc1d5d696c66a69f765b2548cbeeb0e3cf0` |
| pets.png | `33d8bf495d519545fa18098d339806e50674b5b0830c468650706744e6c68aa4` |
| custom.png | `1299529d042c4f02da4a31dfe9c526820af7ef3c8566308e21985c5d72f937bd` |
| timer.png | `648be5ba76f511df71821c3ae31564073944e4e069add74e1aae0987ccf107e4` |
| dialogue.png | `e15c07a53f72d600bf77f438dd8ed0bff05d535f139ff57d8739980cb5bcc1b8` |
| appearance.png | `94c9f04c92b93b6ade20e098b284ec1bf07932122a57e87cf60a382bf5d1e3f2` |
| settings.png | `b1a8fdf32b106ba8292d3d9003968b14d129d7e63acad78c9afca4a588438754` |
| about.png | `5d6993cc8614a6f4042ff835446c5de2301238d68a32db04a23385c841c38ac4` |

程式使用navigationAssets固定ID0–7與RCDATA501–508，與翻譯、資料夾排序、ZIP排序無關。96px整張畫布統一畫在24 DIP方框，不裁切不同動物的原始留白；DPI96/120/144/192/288/384對應24/30/36/48/72/96實體像素。不受視窗寬度、寵物倍率或兩種字號影響。PNG保留原色；主題／高對比保留卡片背景、選取、hover、焦點與文字狀態。

NavigationIcons每次建立設定窗只載入一次，最多8張Bitmap與8個保留串流，約295KB解碼像素加89.8KB壓縮資料，未計GDI+內部管理開銷。每張先限制大小、96×96 RGBA標頭與原始SHA256，再交GDI+解碼；有界negative cache避免壞圖反覆解碼。每次paint只DrawImage，HighQualityBicubic+PixelOffsetHalf+TileFlipXY透明邊緣，不轉單色。Bitmap先於IStream釋放，關窗先清cache再關GDI+。缺失／損壞／解碼失敗直接使用原animal_icons.h向量，不加timer或網路。

新PNG透過navigation.rc編入DesktopPet.exe；原MSIX檔案白名單不新增鬆散PNG路徑。Windows原生測試會載入實際DesktopPet.exe資源並比對八圖SHA256；Package-Store.ps1對staging與MakeAppx解包後EXE各執行同一resources-only檢查。沒有在本Linux環境宣稱真實MSIX已封裝通過。

素材來源與授權：八張PNG由使用者提供並明確指示用於DesktopPet發行整合；ZIP未附獨立授權文字。本記錄不聲稱第三方作者身分或增設未提供的授權條款。原向量備援程式碼仍依專案MIT授權，未修改品牌ICO、Store圖示或寵物動畫。

User-supplied artwork, integrated byte-for-byte under the maintainer's explicit instruction for DesktopPet distribution. No separate license text was included in the archive. Existing vector fallback code remains MIT.
