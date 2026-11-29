// Глобальна без значення
int g;

void setup() {
    Serial.begin(115200);
    // Статична без значення
    static int s;
    // Локальна з явним нулем
    int x{};
    Serial.println(g);
    Serial.println(s);
    Serial.println(x);
}

void loop() {}
