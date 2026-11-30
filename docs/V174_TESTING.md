# v1.7.4 Reminder and UI stability 回歸／實機驗收

基準9b7cc3ad67611f8bb86f50b63c4f32c6465e5b1b（最新v1.7.3 main）。保留37項Windows／22項Linux CTest名稱、246項素材及schema2／Store身分，不重新命名歷史測試。

## 時鐘與提醒

- Timer::Interval.tick只將當前期限消耗為pending，不自動建立下一輪；acknowledge(t)才安排t+interval。1／60／1800／86400秒、20天未確認、重複確認、排隊確認、17分鐘延後、暫停／重啟、舊pending及snooze快照均有模擬時鐘測試。
- 更新core／v152中原固定相位斷言，改驗證確認後完整間隔；保留倒數、日曆鬧鐘、三模式佇列上限、延後不提前、單幀／素材、名稱／安全等其他斷言。這是使用者明確要求的行為變更，不提高資源門檻。
- v171 native新增三語真實HMENU：提醒期間多5個既有命令與分隔線，包含5／10／15／自訂；無提醒維持九項。桌面、泡泡及tray共用既有dispatch與MenuLayer，穿透時仍可用tray。

## 設定中心

- v171 native新增八頁wheel操作，不應增加完整layout或nav paint計數；寵物管理頁在範圍內。反覆resize檢查footer按鈕contained、滑桿最大320 DIP、數字框相鄰。
- size50／300、opacity20／100的draft不得改正式設定或preview group；Apply實際更新size300／opacity60，後續Cancel不改正式值。v172保留原31,426斷言並加6個固定展示／滑桿寬度斷言，共31,432。
- 原v170壓力檔byte-exact；v171原21輪與資源accounting塊不變。新增native UI驗證放在原壓力段之後並再檢查同一+8 GDI／USER上限，避免新驗證提前暖機改變原測量。

## 待Windows實機

1. 提醒到期後，對寵物與泡泡右鍵，確認／延後5、10、15、自訂分鐘；有多組提醒時只操作目前那一組；穿透／隱藏用tray恢復操作。
2. 循環設定1分鐘，提醒出現後等待2分鐘以上；確認後應完整倒數60秒。延後再確認，仍從確認算下一輪；倒數與鬧鐘排程不受影響。
3. 八頁連續wheel／scrollbar／PageUpDown／HomeEnd，尤其寵物管理及首頁：左側圖示、縮圖、卡片、底部不閃爍；頁面／焦點／draft保留。
4. 左右上下四角拖拉、最大化／還原、跨96／120／144／192／288／384 DPI、淺深／高對比：底部按鈕不撕裂／殘影，點擊命中一致。
5. 設定中心size／opacity滑桿不改preview、不影響桌面，Apply／OK後才生效，Cancel不生效；視窗放寬滑桿不超320 DIP。
6. Windows2022／2025 MSVC Release x64全37CTest、冷啟動／八頁暖機／20輪與+8資源上限、實際PE／MakeAppx／MSIX／WACK／provenance。

Linux與交叉物件編譯結果僅見交付VERIFICATION及test-output，不得冒充Windows視覺或原生資源測量。使用者影片／截圖只供診斷，未納入正式素材或MSIX。
