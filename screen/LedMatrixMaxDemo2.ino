// X2. Яскравість і струм модуля MAX7219
//
// setIntensity(0, n) задає, яку частку часу світлодіод горить:
// (2n + 1) / 32, тобто від 1/32 при n = 0 до 31/32 при n = 15.
// Струм у момент світіння задає резистор ISET на модулі, і від n
// він не залежить.
//
// Для вимірювання: амперметр послідовно в дріт VCC між Arduino 5V
// і модулем. Модуль зі всіма 64 точками на n = 15 за даташитом
// бере близько 300 мА, тож починайте з межі 10 А (гніздо 10A):
// на межі 200 мА може згоріти запобіжник мультиметра. З USB
// такий струм ще можна.
//
// Клавіші монітора порту (115200 бод):
//   u  яскравіше (n + 1)
//   d  тьмяніше  (n - 1)
//   a  автоперебір 0..15, по 1,5 с на рівень (будь-яка клавіша зупиняє)
//   p  наступний візерунок: усі 64 -> серце (40) -> один рядок (8) -> нічого

#include <LedControl.h>

const uint8_t DIN_PIN = 11;
const uint8_t CLK_PIN = 13;
const uint8_t CS_PIN  = 10;
const uint16_t AUTO_MS = 1500;

LedControl lc(DIN_PIN, CLK_PIN, CS_PIN, 1);

const uint8_t HEART[8] = {
    0b01100110,
    0b11111111,
    0b11111111,
    0b11111111,
    0b01111110,
    0b00111100,
    0b00011000,
    0b00000000
};

uint8_t level = 0;
uint8_t pattern = 0;
bool autoSweep = false;
uint32_t lastAuto = 0;

void printLevel() {
    Serial.print(F("яскравість "));
    Serial.print(level);
    Serial.print(F(": світиться "));
    Serial.print(2 * level + 1);
    Serial.println(F("/32 часу"));
}

void setLevel(uint8_t n) {
    level = n;
    lc.setIntensity(0, level);
    printLevel();
}

void showPattern() {
    for (uint8_t r = 0; r < 8; r++) {
        uint8_t bits = 0;
        if (pattern == 0) {
            bits = 0b11111111;
        } else if (pattern == 1) {
            bits = HEART[r];
        } else if (pattern == 2) {
            bits = (r == 0) ? 0b11111111 : 0;
        }
        lc.setRow(0, r, bits);
    }
    if (pattern == 0) {
        Serial.println(F("візерунок: усі 64 точки"));
    } else if (pattern == 1) {
        Serial.println(F("візерунок: серце, 40 точок"));
    } else if (pattern == 2) {
        Serial.println(F("візерунок: один рядок, 8 точок"));
    } else {
        Serial.println(F("візерунок: нічого не світиться"));
    }
}

void handleKey(char k) {
    if (k == '\n' || k == '\r') {
        return;
    }
    if (autoSweep) {
        autoSweep = false;
        Serial.println(F("автоперебір зупинено"));
        return;
    }
    if (k == 'u' && level < 15) {
        setLevel(level + 1);
    } else if (k == 'd' && level > 0) {
        setLevel(level - 1);
    } else if (k == 'a') {
        autoSweep = true;
        lastAuto = millis();
        setLevel(0);
    } else if (k == 'p') {
        pattern = (pattern + 1) % 4;
        showPattern();
    }
}

void setup() {
    Serial.begin(115200);
    lc.shutdown(0, false);
    lc.clearDisplay(0);
    Serial.println(F("X2. Яскравість. Клавіші: u d a p"));
    setLevel(0);
    showPattern();
}

void loop() {
    if (Serial.available()) {
        handleKey(Serial.read());
    }

    if (autoSweep && millis() - lastAuto >= AUTO_MS) {
        lastAuto = millis();
        if (level < 15) {
            setLevel(level + 1);
        } else {
            autoSweep = false;
            Serial.println(F("автоперебір завершено"));
        }
    }
}
