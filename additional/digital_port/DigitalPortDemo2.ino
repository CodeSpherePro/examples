// Друкуємо адреси регістрів портів і порівнюємо їх з
// адресою, з якої починається звичайна пам'ять (SRAM).

// show() отримує два параметри.
//
// name - підпис. F("...") залишає текст у Flash і не
//   займає SRAM. Тип __FlashStringHelper каже
//   Serial.print, що читати треба саме з Flash.
//
// addr - адреса регістра. PINB виглядає як змінна, але
//   це макрос: (*(volatile uint8_t*)0x23), тобто "байт
//   за адресою 0x23". Знак & бере цю адресу, сам регістр
//   при цьому не читається. volatile лишаємо, бо вказівник
//   на volatile не перетворюється на звичайний void*.
void show(const __FlashStringHelper* name,
volatile void* addr) {
    uint16_t a = (uint16_t)addr;   // адреса як число
    Serial.print(name);
    Serial.print(F(" адреса 0x"));
    Serial.print(a, HEX);

    // Кожен регістр має дві адреси: адресу даних і
    // I/O-адресу, яка менша на 0x20. Команди sbi і cbi
    // знають лише I/O-адреси 0x00..0x1F.
    if (a >= 0x20 && a < 0x40) {
        Serial.print(F(", I/O адреса 0x"));
        Serial.print(a - 0x20, HEX);
        Serial.println(F(": sbi/cbi можливі"));
    } else if (a >= 0x40 && a < 0x60) {
        // I/O-адреси 0x20..0x3F: тільки in/out.
        Serial.print(F(", I/O адреса 0x"));
        Serial.print(a - 0x20, HEX);
        Serial.println(F(": лише in/out, sbi/cbi ні"));
    } else {
        // Від 0x60 і вище: тільки lds/sts.
        Serial.println(F(": розширений I/O, лише lds/sts"));
    }
}

void setup() {
    Serial.begin(115200);

    // Порт B: піни D8-D13.
    show(F("PINB  "), &PINB);
    show(F("DDRB  "), &DDRB);
    show(F("PORTB "), &PORTB);

    // Порт C: піни A0-A5.
    show(F("PINC  "), &PINC);
    show(F("DDRC  "), &DDRC);
    show(F("PORTC "), &PORTC);

    // Порт D: піни D0-D7.
    show(F("PIND  "), &PIND);
    show(F("DDRD  "), &DDRD);
    show(F("PORTD "), &PORTD);

    // Регістр таймера 2 лежить далі, за межею sbi/cbi.
    show(F("TCCR2A"), &TCCR2A);

    // З цієї адреси починається звичайна пам'ять (SRAM),
    // тобто та, де живуть наші змінні. Усе, що нижче,
    // це регістри.
    Serial.print(F("початок SRAM (RAMSTART) 0x"));
    Serial.println((uint16_t)RAMSTART, HEX);
}

void loop() {}
