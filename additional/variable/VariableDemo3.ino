// Межі зон дає компонувальник
extern int __data_start;
extern int __data_end;
extern int __bss_end;
extern int __heap_start;

// Глобальна зі значенням: зона .data
int a = 5;
// Глобальна без значення: зона .bss
int b;

// Друкує підпис і адресу
// Підписи через F() лишаються у Flash і не роздувають .data
void show(const __FlashStringHelper* name, void* addr) {
    Serial.print(name);
    Serial.print(' ');
    Serial.println((uint16_t)addr, HEX);
}

void setup() {
    Serial.begin(115200);
    // Статична локальна теж лягає в .bss
    static int c;
    // Звичайна локальна: стек
    int d = 1;
    // Пам'ять з купи
    int* e = (int*)malloc(2);

    // Спочатку межі зон
    show(F(".data початок"), &__data_start);
    show(F(".data кінець"), &__data_end);
    show(F(".bss кінець"), &__bss_end);
    show(F("купа початок"), &__heap_start);
    // Потім адреси наших змінних
    show(F("a (.data)"), &a);
    show(F("b (.bss)"), &b);
    show(F("c static (.bss)"), &c);
    show(F("e malloc (купа)"), e);
    show(F("d локальна (стек)"), &d);
    // Кінець SRAM
    show(F("кінець SRAM"), (void*)RAMEND);
}

void loop() {}