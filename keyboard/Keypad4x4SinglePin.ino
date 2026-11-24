// Пін клавіатури
const byte PIN = A0;

// Назви клавіш у порядку калібрування
const char names[16] = {
    '1','2','3','A',
    '4','5','6','B',
    '7','8','9','C',
    '*','0','#','D'
};

// Значення зі скетча калібрування
const int vals[16] = {
    656, 681, 702, 721,
    573, 610, 640, 667,
    442, 500, 548, 589,
    195, 307, 394, 464
};

// Вище цього значення клавіша не натиснута
const int IDLE = 870;

// Допустиме відхилення від еталона
const int TOL = 5;

// Шукаємо найближче значення в таблиці
char decode(int v) {
    byte best = 0;
    int bestDiff = 9999;
    for (byte i = 0; i < 16; i++) {
        int d = abs(v - vals[i]);
        if (d < bestDiff) {
            bestDiff = d;
            best = i;
        }
    }
    // Занадто далеко від еталона: ігноруємо
    return bestDiff <= TOL ? names[best] : 0;
}

void setup() {
    Serial.begin(9600);
}

void loop() {
    static int last = 0;
    static byte stable = 0;
    static char current = 0;

    int v = analogRead(PIN);
    delay(5);

    // Рахуємо відліки, що майже не змінюються
    if (abs(v - last) <= 3) {
        if (stable < 255) stable++;
    } else {
        stable = 0;
    }
    last = v;

    // Сигнал ще не встановився
    if (stable < 4) return;

    char key = v > IDLE ? 0 : decode(v);

    // Реагуємо тільки на зміну
    if (key != current) {
        if (key) {
            Serial.print("Натиснуто: ");
            Serial.println(key);
        }
        current = key;
    }
}