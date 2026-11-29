void counter() {
    // Створюється заново при кожному виклику
    int local{};
    // Живе весь час, але видна лише тут
    static int kept{};
    local++;
    kept++;
    Serial.print(local);
    Serial.print(" ");
    Serial.println(kept);
}

void setup() {
    Serial.begin(115200);
    Serial.println();
    counter();
    counter();
    counter();
}

void loop() {}