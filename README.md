# HC-SR04 Sample for UIAPduino (Arduino)

UIAPduino（CH32V003）で HC-SR04 超音波距離センサーを使うサンプルです。

## ピン配置

| HC-SR04 | UIAPduino | 説明 |
|---------|-----------|------|
| VCC     | 5V        |      |
| GND     | GND       |      |
| TRIG    | 5 (PC3)   | 出力 |
| ECHO    | 9 (PC7)   | 入力 |

LED 出力：ピン 2 (PC0)（距離 > 10cm で HIGH）

## 動作

- 500ms ごとに距離を計測し、シリアルモニタに出力（単位：cm）
- 距離が 10cm を超えると LED が点灯

## ビルド環境

- Arduino IDE
- ボード：`UIAP > CH32V00x_EVT`
- ボードマネージャ URL：`https://www.uiap.jp/uiapduino/package_uiap_index.json`

## 実装上の注意

### `micros()` のバグ回避（`myMicros()`）

CH32V003 の SysTick はアップカウントだが、Arduino フレームワークの `getCurrentMicros()` がダウンカウント前提で実装されているため、`micros()` が 1ms 周期内で単調増加しない。

これにより `pulseIn()` のタイムアウト判定が即座に発火し、常に 0 を返すバグがある。

`myMicros()` で正しい計算式に修正している：

```cpp
// 誤（フレームワーク実装）：ダウンカウント前提
(tms - cnt) * 1000 / tms

// 正（myMicros）：アップカウント
(cnt * 1000) / tms
```

### `pulseIn()` の代替実装（`myPulseIn()`）

上記の `micros()` バグにより Arduino 標準の `pulseIn()` が動作しないため、`myMicros()` を使った独自実装で代替している。
