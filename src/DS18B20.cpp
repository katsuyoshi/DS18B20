#include "DS18B20.h"

DS18B20::DS18B20(int pin, int repeats, int expectedCount)
    : _oneWire(pin)
    , _device(&_oneWire)
    , _repeats(repeats < 1 ? 1 : repeats)
    , _expectedCount(expectedCount)
    , _count(0)
    , _temperatures(nullptr)
    , _channelMap(nullptr)
{
}

DS18B20::~DS18B20() {
    delete[] _temperatures;
    delete[] _channelMap;
}

void DS18B20::begin() {
    _device.begin();
    int detected = _device.getDeviceCount();
    _count = (_expectedCount > 0) ? _expectedCount : detected;
    delete[] _temperatures;
    delete[] _channelMap;
    _temperatures = new float[_count];
    _channelMap = new int[_count];
    for (int i = 0; i < _count; i++) {
        _temperatures[i] = DEVICE_DISCONNECTED_C;
        _channelMap[i] = i;
    }

    // ダミー読み取り (電源投入直後の 85℃ 回避)
    _device.requestTemperatures();
}

void DS18B20::measure() {
    if (_count == 0) return;

    // buf[sensor][repeat] に全測定値を格納
    float* buf = new float[_count * _repeats];
    for (int r = 0; r < _repeats; r++) {
        _device.requestTemperatures();
        for (int s = 0; s < _count; s++) {
            buf[s * _repeats + r] = _device.getTempCByIndex(s);
        }
    }

    // センサーごとにエラー値を除外してメディアン計算
    float* valid = new float[_repeats];
    for (int s = 0; s < _count; s++) {
        int n = 0;
        for (int r = 0; r < _repeats; r++) {
            float v = buf[s * _repeats + r];
            if (!isError(v) && v != 85.0f) {
                valid[n++] = v;
            }
        }
        if (n > 0) {
            _temperatures[s] = median(valid, n);
        } else {
            _temperatures[s] = DEVICE_DISCONNECTED_C;
        }
    }
    delete[] valid;
    delete[] buf;
}

int DS18B20::count() const {
    return _count;
}

float DS18B20::temperature(int index) const {
    if (index < 0 || index >= _count) return DEVICE_DISCONNECTED_C;
    return _temperatures[_channelMap[index]];
}

void DS18B20::swapChannels(int a, int b) {
    if (a < 0 || a >= _count || b < 0 || b >= _count) return;
    int tmp = _channelMap[a];
    _channelMap[a] = _channelMap[b];
    _channelMap[b] = tmp;
}

void DS18B20::setRepeats(int repeats) {
    _repeats = repeats < 1 ? 1 : repeats;
}

bool DS18B20::isError(float temp) {
    return (temp <= -127.0f);
}

// ===== Private =====

int DS18B20::compareFloat(const void* a, const void* b) {
    float fa = *(const float*)a;
    float fb = *(const float*)b;
    if (fa < fb) return -1;
    if (fa > fb) return 1;
    return 0;
}

float DS18B20::median(float* buf, int n) {
    qsort(buf, n, sizeof(float), compareFloat);
    if (n % 2 == 0) {
        return (buf[n / 2 - 1] + buf[n / 2]) / 2.0f;
    }
    return buf[n / 2];
}
