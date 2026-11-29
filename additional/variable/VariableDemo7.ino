// int, 2 байти
auto a = 5;
// число не влізло в int, тому long
auto b = 40000;
// double на AVR це теж 4 байти
auto c = 3.14;
auto d = 'A';
// Той самий тип, що в a
decltype(a) k = 7;

void setup() {
    Serial.begin(115200);
    Serial.println(sizeof(a));
    Serial.println(sizeof(b));
    Serial.println(sizeof(c));
    Serial.println(sizeof(d));
    Serial.println(sizeof(k));
}

void loop() {}