// Міряємо, за скільки мікросекунд виконується 10 000
// циклів "підняти й опустити пін 13" двома способами:
//   1) digitalWrite(13, HIGH / LOW) - функція Arduino
//   2) PORTB |= ... / PORTB &= ~... - прямий запис
//      у регістр порту
//
// Щоб порівняння було чесним, віднімаємо порожній цикл.
// Усі три цикли мають однаковий каркас, тож віднімання
// прибирає лише витрати самого циклу.

// noinline забороняє компілятору вбудувати функцію в
// setup(). Тоді кожен тест - окремий шматок коду з
// однаковою структурою циклу.
#define NOINL __attribute__((noinline))

const uint16_t N = 10000;   // ітерацій в одному тесті
const uint8_t REPEATS = 5;  // повторів, беремо найкращий

// ---- Порожній цикл: база для віднімання ----
// asm volatile("") - порожня вставка. Нічого не робить,
// але компілятор не має права викинути такий цикл.
NOINL uint32_t testEmpty() {
    uint32_t t0 = micros();            // час початку, мкс
    for (uint16_t i = 0; i < N; i++) {
        asm volatile("");
    }
    return micros() - t0;              // скільки тривав
}

// ---- Тест 1: digitalWrite ----
// В одній ітерації два записи: HIGH і LOW.
NOINL uint32_t testArduino() {
    uint32_t t0 = micros();
    for (uint16_t i = 0; i < N; i++) {
        digitalWrite(13, HIGH);
        digitalWrite(13, LOW);
    }
    return micros() - t0;
}

// ---- Тест 2: прямий запис у порт ----
// PORTB |= _BV(5)   встановити біт 5 (пін 13 = HIGH)
// PORTB &= ~_BV(5)  скинути біт 5   (пін 13 = LOW)
// Компілятор перетворює їх на команди sbi і cbi.
NOINL uint32_t testDirect() {
    uint32_t t0 = micros();
    for (uint16_t i = 0; i < N; i++) {
        PORTB |= _BV(5);
        PORTB &= ~_BV(5);
    }
    return micros() - t0;
}

// Запускає тест REPEATS разів і повертає найкращий час.
// Мінімум відсікає запуски, в які втрутилось переривання
// таймера. Самі переривання не вимикаємо: micros()
// без них не працює.
uint32_t best(uint32_t (*fn)()) {
    uint32_t m = 0xFFFFFFFFUL;
    for (uint8_t r = 0; r < REPEATS; r++) {
        uint32_t t = fn();
        if (t < m) m = t;
    }
    return m;
}

// Перетворює мікросекунди у такти процесора.
// На 16 МГц в одній мкс 16 тактів (F_CPU / 1 000 000).
// divisor - скільки операцій було за цей час.
float cycles(long us, uint16_t divisor) {
    return (float)us * (F_CPU / 1000000UL) / (float)divisor;
}

void setup() {
    Serial.begin(115200);
    pinMode(13, OUTPUT);

    uint32_t tEmpty = best(testEmpty);
    uint32_t tArduino = best(testArduino);
    uint32_t tDirect = best(testDirect);

    // "Чисто" = тест мінус порожній цикл.
    long netA = (long)tArduino - (long)tEmpty;
    long netD = (long)tDirect - (long)tEmpty;

    Serial.print(F("порожній цикл : "));
    Serial.print(tEmpty);
    Serial.print(F(" мкс, "));
    Serial.print(cycles(tEmpty, N), 1);
    Serial.println(F(" такт/ітерацію"));

    // Записів удвічі більше за ітерацій: HIGH і LOW.
    Serial.print(F("digitalWrite  : "));
    Serial.print(tArduino);
    Serial.print(F(" мкс, чисто "));
    Serial.print(netA);
    Serial.print(F(" мкс, "));
    Serial.print(cycles(netA, 2 * N), 1);
    Serial.println(F(" такт/запис"));

    Serial.print(F("прямий PORTB  : "));
    Serial.print(tDirect);
    Serial.print(F(" мкс, чисто "));
    Serial.print(netD);
    Serial.print(F(" мкс, "));
    Serial.print(cycles(netD, 2 * N), 1);
    Serial.println(F(" такт/запис"));

    // Скільки разів digitalWrite повільніший.
    if (netD > 0) {
        Serial.print(F("відношення    : "));
        Serial.println((float)netA / (float)netD, 1);
    }
}

void loop() {}
