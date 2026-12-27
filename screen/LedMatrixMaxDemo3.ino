// X3. Картинки з масиву і скільки коштує одна команда
//
// Ті самі три картинки, що в M3 минулого відео: 8 байтів, по
// байту на рядок, старший біт це лівий стовпець. Але тепер
// Arduino не сканує рядки: вона один раз відсилає 8 команд
// setRow, а далі MAX7219 показує картинку сам.
//
// Після кожної картинки монітор друкує, скільки мікросекунд
// зайняла одна команда setRow і весь кадр з 8 команд.
// LedControl шле біти програмно (shiftOut на digitalWrite), а не
// апаратним SPI, тому час помітний.
//
// Клавіші монітора порту (115200 бод):
//   1  серце
//   2  смайлик
//   3  стрілка вправо
//   l  та сама картинка через 64 виклики setLed (порівняти час)
//
// Орієнтація: якщо тест o в X1 показав не літеру Г, виставте
// SWAP_XY / FLIP_X / FLIP_Y, поки серце не стане рівно.

#include <LedControl.h>

const uint8_t DIN_PIN = 11;
const uint8_t CLK_PIN = 13;
const uint8_t CS_PIN  = 10;
const uint8_t BRIGHTNESS = 2;

const bool SWAP_XY = false;   // картинка лежить на боці
const bool FLIP_X  = false;   // дзеркально зліва направо
const bool FLIP_Y  = false;   // догори дриґом

LedControl lc(DIN_PIN, CLK_PIN, CS_PIN, 1);

const uint8_t IMAGES[3][8] = {
    {  // серце
        0b01100110,
        0b11111111,
        0b11111111,
        0b11111111,
        0b01111110,
        0b00111100,
        0b00011000,
        0b00000000
    },
    {  // смайлик
        0b00111100,
        0b01000010,
        0b10100101,
        0b10000001,
        0b10100101,
        0b10011001,
        0b01000010,
        0b00111100
    },
    {  // стрілка вправо
        0b00001000,
        0b00001100,
        0b00001110,
        0b11111111,
        0b11111111,
        0b00001110,
        0b00001100,
        0b00001000
    }
};

uint8_t chosen = 0;

bool pixel(const uint8_t* img, uint8_t r, uint8_t c) {
    if (FLIP_Y) {
        r = 7 - r;
    }
    if (FLIP_X) {
        c = 7 - c;
    }
    if (SWAP_XY) {
        uint8_t t = r;
        r = c;
        c = t;
    }
    return img[r] & (0x80 >> c);
}

// Перекладає картинку під орієнтацію модуля.
void orient(const uint8_t* img, uint8_t* out) {
    for (uint8_t r = 0; r < 8; r++) {
        uint8_t bits = 0;
        for (uint8_t c = 0; c < 8; c++) {
            if (pixel(img, r, c)) {
                bits |= 0x80 >> c;
            }
        }
        out[r] = bits;
    }
}

void printImage(const uint8_t* img) {
    for (uint8_t r = 0; r < 8; r++) {
        uint8_t bits = img[r];
        for (int8_t b = 7; b >= 0; b--) {
            Serial.print(((bits >> b) & 1) ? '#' : '.');
        }
        Serial.print(F("   "));
        for (int8_t b = 7; b >= 0; b--) {
            Serial.print((bits >> b) & 1);
        }
        Serial.println();
    }
}

void drawByRows(uint8_t n) {
    uint8_t out[8];
    orient(IMAGES[n], out);

    uint32_t t0 = micros();
    lc.setRow(0, 0, out[0]);
    uint32_t t1 = micros();
    for (uint8_t r = 1; r < 8; r++) {
        lc.setRow(0, r, out[r]);
    }
    uint32_t t2 = micros();

    printImage(IMAGES[n]);
    Serial.print(F("один setRow: "));
    Serial.print(t1 - t0);
    Serial.print(F(" мкс, кадр з 8 setRow: "));
    Serial.print(t2 - t0);
    Serial.println(F(" мкс"));
    Serial.println();
}

void drawByLeds(uint8_t n) {
    uint8_t out[8];
    orient(IMAGES[n], out);
    lc.clearDisplay(0);

    uint32_t t0 = micros();
    for (uint8_t r = 0; r < 8; r++) {
        for (uint8_t c = 0; c < 8; c++) {
            lc.setLed(0, r, c, out[r] & (0x80 >> c));
        }
    }
    uint32_t t1 = micros();

    Serial.print(F("та сама картинка через 64 setLed: "));
    Serial.print(t1 - t0);
    Serial.println(F(" мкс"));
    Serial.println();
}

void choose(uint8_t n) {
    chosen = n;
    if (n == 0) {
        Serial.println(F("серце"));
    } else if (n == 1) {
        Serial.println(F("смайлик"));
    } else {
        Serial.println(F("стрілка вправо"));
    }
    drawByRows(n);
}

void setup() {
    Serial.begin(115200);
    lc.shutdown(0, false);
    lc.setIntensity(0, BRIGHTNESS);
    lc.clearDisplay(0);
    Serial.println(F("X3. Картинки. Клавіші 1, 2, 3, l."));
    choose(0);
}

void loop() {
    if (Serial.available()) {
        char k = Serial.read();
        if (k >= '1' && k <= '3') {
            choose(k - '1');
        } else if (k == 'l') {
            drawByLeds(chosen);
        }
    }
}
