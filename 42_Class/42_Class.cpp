#include <iostream>
#include <windows.h>

class Money {
private:
    int nominal; // номинал купюры
    int amount;  // количество купюр

    // Статическое поле для подсчета количества существующих экземпляров класса
    static int count;

public:
    // 1. Конструктор без параметров (по умолчанию)
    Money() : nominal(0), amount(0) {
        ++count;
    }

    // 2. Конструктор инициализации
    Money(int nom, int amt) : nominal(nom), amount(amt) {
        ++count;
    }

    // Конструктор копирования (нужен для корректного подсчета объектов при возврате по значению)
    Money(const Money& other) : nominal(other.nominal), amount(other.amount) {
        ++count;
    }

    // Деструктор (уменьшает счетчик при уничтожении объекта)
    ~Money() {
        --count;
    }

    // Статический метод для получения текущего количества объектов
    static int getCount() {
        return count;
    }

    // --- Методы по условию задачи ---

    // Вывести номинал и количество купюр на экран
    void print() const {
        std::cout << "Номинал: " << nominal << " руб. | Количество: " << amount
                  << " шт. | Итого: " << totalSum() << " руб.\n";
    }

    // Установить значение полей
    void setValues(int nom, int amt) {
        nominal = nom;
        amount = amt;
    }

    // Рассчитать сумму денег
    int totalSum() const {
        return nominal * amount;
    }

    // Определить, хватит ли денежных средств на покупку товара на сумму X рублей
    bool isEnough(int x) const {
        return totalSum() >= x;
    }

    // Определить, сколько штук товара стоимости Y рублей можно купить
    int maxItemsCanBuy(int y) const {
        if (y <= 0) return 0; // защита от деления на ноль или некорректной цены
        return totalSum() / y;
    }

    // --- Перегрузка операторов ---

    // Префиксный ++ (++m): увеличивает amount на 1 и возвращает измененный объект
    Money& operator++() {
        ++amount;
        return *this;
    }

    // Постфиксный ++ (m++): сохраняет старое состояние, увеличивает amount, возвращает старое
    Money operator++(int) {
        Money temp(*this);
        ++amount;
        return temp;
    }

    // Префиксный -- (--m): уменьшает amount на 1 (не уходя в минус)
    Money& operator--() {
        if (amount > 0) {
            --amount;
        }
        return *this;
    }

    // Постфиксный -- (m--): сохраняет старое состояние, уменьшает amount
    Money operator--(int) {
        Money temp(*this);
        if (amount > 0) {
            --amount;
        }
        return temp;
    }

    // Операция + (m + scalar): добавляет к значению поля amount значение скаляра
    Money operator+(int scalar) const {
        return Money(nominal, amount + scalar);
    }

    // Дружественная функция для коммутативности (scalar + m)
    friend Money operator+(int scalar, const Money& m) {
        return Money(m.nominal, m.amount + scalar);
    }
};

// Инициализация статического поля вне класса
int Money::count = 0;

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    std::cout << "Объектов в начале: " << Money::getCount() << "\n\n";

    // Демонстрация конструкторов
    Money m1;               // конструктор без параметров
    Money m2(500, 4);       // конструктор инициализации (4 купюры по 500 руб. = 2000 руб.)

    std::cout << "Созданы m1 и m2. Активных объектов: " << Money::getCount() << "\n";
    m1.print();
    m2.print();

    // Демонстрация setValues
    std::cout << "\nУстанавливаем поля для m1 (100 руб., 7 шт.):\n";
    m1.setValues(100, 7);
    m1.print();

    // Проверка покупки и расчёта количества товара
    int priceX = 1800;
    int itemPriceY = 350;
    std::cout << "\nПроверка для m2 (" << m2.totalSum() << " руб.):\n";
    std::cout << "Хватит ли на товар за " << priceX << " руб.? "
              << (m2.isEnough(priceX) ? "Да" : "Нет") << "\n";
    std::cout << "Сколько штук товара по " << itemPriceY << " руб. можно купить? "
              << m2.maxItemsCanBuy(itemPriceY) << " шт.\n";

    // Демонстрация перегрузки ++ и --
    std::cout << "\nПерегрузка ++ и -- для m2:\n";
    ++m2; // префиксный ++ (стало 5 купюр)
    std::cout << "После ++m2: ";
    m2.print();

    --m2; // префиксный -- (снова 4 купюры)
    std::cout << "После --m2: ";
    m2.print();

    // Демонстрация перегрузки + со скаляром
    std::cout << "\nПерегрузка + (добавление 3 купюр к m1):\n";
    Money m3 = m1 + 3; // создается новый объект с amount = 7 + 3 = 10
    m3.print();

    std::cout << "\nАктивных объектов перед выходом из main: " << Money::getCount() << "\n";

    return 0;
}