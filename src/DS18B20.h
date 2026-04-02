#ifndef DS18B20_H
#define DS18B20_H

#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>

class DS18B20 {
public:
    // pin: 1-Wire データピン
    // repeats: メディアン計算用の測定回数 (デフォルト 1)
    // expectedCount: -1=自動検出, 正の値=センサー数を指定
    DS18B20(int pin, int repeats = 1, int expectedCount = -1);
    ~DS18B20();

    void begin();

    // 全センサーの温度を測定 (メディアンフィルタ適用)
    void measure();

    // バス上のセンサー数
    int count() const;

    // index 番目のセンサーの温度 (℃)
    float temperature(int index = 0) const;

    // 測定回数を変更
    void setRepeats(int repeats);

    // チャンネルマッピング: 論理インデックスの入れ替え
    // 例: swapChannels(0, 1) で CH0 と CH1 を入れ替え
    void swapChannels(int a, int b);

    // エラー判定 (センサー未接続等で -127℃ 以下)
    static bool isError(float temp);

private:
    OneWire _oneWire;
    DallasTemperature _device;
    int _repeats;
    int _expectedCount;
    int _count;
    float* _temperatures;
    int* _channelMap;

    static int compareFloat(const void* a, const void* b);
    float median(float* buf, int n);
};

#endif
