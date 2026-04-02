# DS18B20

DS18B20 温度センサー用の Arduino ラッパーライブラリ。OneWire + DallasTemperature をラップし、複数センサー対応・メディアンフィルタリングを提供します。

## 対応ハードウェア

- DS18B20 1-Wire 温度センサー (1 本〜複数本)
- ESP32 / ESP32-S3 / ESP32-C3 等

## 接続

| DS18B20 ピン | 接続先 |
|---|---|
| VCC (赤) | 3.3V |
| GND (黒) | GND |
| DATA (黄) | ESP32 GPIO + 4.7kΩ プルアップ |

複数センサーは同一 DATA ピンにパラレル接続可能。

## インストール

### PlatformIO

`platformio.ini` に以下を追加:

```ini
lib_deps =
    /path/to/DS18B20
```

## 使い方

### 基本 (単一センサー)

```cpp
#include <Arduino.h>
#include <DS18B20.h>

DS18B20 sensor(4);  // GPIO4

void setup() {
    Serial.begin(115200);
    sensor.begin();
}

void loop() {
    sensor.measure();
    Serial.printf("Temp: %.1f C\n", sensor.temperature());
    delay(2000);
}
```

### 複数センサー + メディアンフィルタ

```cpp
DS18B20 sensor(4, 5);  // GPIO4, 5回測定のメディアン
sensor.begin();
Serial.printf("Found %d sensors\n", sensor.count());

sensor.measure();
for (int i = 0; i < sensor.count(); i++) {
    Serial.printf("Sensor %d: %.1f C\n", i, sensor.temperature(i));
}
```

## API

### コンストラクタ

```cpp
DS18B20(int pin, int repeats = 1, int expectedCount = -1)
```

- `pin`: 1-Wire データピンの GPIO 番号
- `repeats`: メディアン計算用の測定回数 (デフォルト 1 = フィルタなし)
- `expectedCount`: センサー数を指定 (-1 = 自動検出)。接続不良で検出数が不安定な場合に固定値を指定

### メソッド

| メソッド | 説明 |
|---|---|
| `begin()` | 1-Wire バス初期化、センサー数を自動検出 |
| `measure()` | 全センサーの温度を測定 (メディアンフィルタ適用) |
| `count()` | バス上のセンサー数 |
| `temperature(index)` | index 番目のセンサーの温度 (℃)。index 省略で 0 番目 |
| `setRepeats(n)` | 測定回数を変更 |
| `swapChannels(a, b)` | チャンネル a と b の論理インデックスを入れ替え |
| `isError(temp)` | エラー判定 (-127℃ 以下で true) |

## チャンネルマッピング

DS18B20 の検出順は ROM アドレスに依存するため、物理的な接続順と一致しない場合があります。`swapChannels()` で論理インデックスを入れ替えることができます。

```cpp
DS18B20 sensor(4, 5);
sensor.begin();
// デフォルト: sensor 0 = 気温, sensor 1 = 水温 だが実際は逆の場合
sensor.swapChannels(0, 1);
// これ以降 sensor.temperature(0) = 水温, sensor.temperature(1) = 気温
```

## エラー対策

`measure()` は読み取りエラー (-127℃) や電源投入直後の異常値 (85℃) を自動的に除外します。

- 内部で最低 3 回測定し、有効な値のみでメディアンを計算
- 全測定がエラーの場合は `DEVICE_DISCONNECTED_C` を返す (`isError()` で検出可能)

## メディアンフィルタ

`repeats > 1` の場合、各センサーについて指定回数の測定を行い、中央値を返します。

- 奇数回: 中央の値を使用
- 偶数回: 中央 2 値の平均を使用

ノイズの多い環境や安定した読み取りが必要な場合に `repeats = 5` 程度を推奨。

## 依存ライブラリ

- [OneWire](https://github.com/PaulStoffregen/OneWire) ^2.3.8
- [DallasTemperature](https://github.com/milesburton/Arduino-Temperature-Control-Library) ^4.0.4

## ライセンス

MIT
