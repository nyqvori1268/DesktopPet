# DesktopPet
原生 Windows 11 x64、C++20／Win32、MSIX；MIT、無聲、離線、無遙測。不加入大型依賴。正式版本只透過 Microsoft Store；GitHub 保留開源及歷史 Release，不新增自建更新器或 Portable 發行。
版本唯一來源 CMakeLists.txt；商店身分 store/identity.json，不改正式 Publisher。使用者資料透過 ApplicationData LocalFolder，不寫安裝目錄；保留未知 schema 防覆寫、原子保存與復原副本。翻譯集中 src/i18n.h，不翻譯使用者內容，不重製既有動畫。
建置：`cmake -S . -B build -A x64`、`cmake --build build --config Release --parallel`。
測試：`ctest --test-dir build -C Release --output-on-failure`、`./tools/Test-PE.ps1`。
Linux：`g++ -std=c++20 -Wall -Wextra -pedantic -Isrc tests/core_tests.cpp -o core_tests && ./core_tests`。
商店封裝：`./tools/Package-Store.ps1 -Mode Submission`，詳 docs/RELEASE.md。不得生成／提交私鑰、操作根憑證或自行上架。Windows GUI、效能、MSIX 安裝及認證須實測，未執行不可寫通過。

1.7.0：設定中心 SettingsCenter／共用 UITheme；裝飾採 decorationIds 穩定字串。Config schema1→2，未知3以上禁寫；舊版2不相容保護不可放寬。25 身分外觀獨立；草稿合併不得覆蓋即時計時。既有238素材／資料與品牌不得重製。新增測試 v170_appearance_settings／v170_sources／v170_native_center。
