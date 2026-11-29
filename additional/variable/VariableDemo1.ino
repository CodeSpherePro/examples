// Забороняємо вбудовувати функції,
// щоб кожен виклик мав власне місце на стеку
#define NOINL __attribute__((noinline))

NOINL void probeInt(bool write) {
    // Малий int у стеку
    volatile int x;
    // Записуємо число лише при першому виклику
    if (write) x = 0x1234;
    Serial.print("int    адреса ");
    // Адреса змінної: однакова в обох викликах
    Serial.print((uint16_t)&x, HEX);
    Serial.print(" значення ");
    // Другий виклик читає змінну, якій нічого не присвоєно
    Serial.println(x);
}

NOINL void probeArr(bool write) {
    // Масив у стеку
    volatile int buf[8];
    // Заповнюємо масив лише при першому виклику
    if (write) {
        for (byte i = 0; i < 8; i++) buf[i] = 0x1234;
    }
    Serial.print("масив  адреса ");
    Serial.print((uint16_t)&buf[0], HEX);
    Serial.print(" значення ");
    // Читаємо елемент, якому в другому виклику нічого не присвоєно
    Serial.println(buf[3]);
}

void setup() {
    Serial.begin(115200);
    Serial.println();
    // Спочатку пишемо число, потім читаємо без запису
    probeInt(true);
    probeInt(false);
    probeArr(true);
    probeArr(false);
}

void loop() {}