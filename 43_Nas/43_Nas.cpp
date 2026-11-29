#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

// 1. Абстрактный базовый класс
class Transport {
protected:
    string brand;
    string number;
    double speed;
    double capacity;

public:
    Transport(string b, string n, double s, double c) {
        brand = b;
        number = n;
        speed = s;
        capacity = c;
    }

    virtual ~Transport() {}

    virtual double getCapacity() = 0;
    virtual void print() = 0;
};

// 2. Легковой автомобиль
class Car : public Transport {
public:
    Car(string b, string n, double s, double c) : Transport(b, n, s, c) {}

    double getCapacity() override {
        return capacity;
    }

    void print() override {
        cout << "Автомобиль: " << brand << " (" << number << "), скорость: " << speed
             << ", грузоподъемность: " << getCapacity() << " кг\n";
    }
};

// 3. Мотоцикл
class Motorbike : public Transport {
private:
    bool hasSidecar;

public:
    Motorbike(string b, string n, double s, double c, bool sidecar)
        : Transport(b, n, s, c) {
        hasSidecar = sidecar;
    }

    double getCapacity() override {
        if (hasSidecar == true) {
            return capacity;
        }
        return 0;
    }

    void print() override {
        cout << "Мотоцикл: " << brand << " (" << number << "), скорость: " << speed
             << ", коляска: " << (hasSidecar ? "есть" : "нет")
             << ", грузоподъемность: " << getCapacity() << " кг\n";
    }
};

// 4. Грузовик
class Truck : public Transport {
private:
    bool hasTrailer;

public:
    Truck(string b, string n, double s, double c, bool trailer)
        : Transport(b, n, s, c) {
        hasTrailer = trailer;
    }

    double getCapacity() override {
        if (hasTrailer == true) {
            return capacity * 2;
        }
        return capacity;
    }

    void print() override {
        cout << "Грузовик: " << brand << " (" << number << "), скорость: " << speed
             << ", прицеп: " << (hasTrailer ? "есть" : "нет")
             << ", грузоподъемность: " << getCapacity() << " кг\n";
    }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int n;
    cout << "Введите количество машин в базе: ";
    cin >> n;

    // Динамический массив указателей на базовый класс
    Transport** base = new Transport*[n];

    // Ввод машин с клавиатуры
    for (int i = 0; i < n; i++) {
        int type;
        cout << "\nМашина #" << i + 1 << " (1 - Автомобиль, 2 - Мотоцикл, 3 - Грузовик): ";
        cin >> type;

        string brand, number;
        double speed, capacity;

        cin.ignore(); // очищаем перенос строки перед getline
        cout << "Марка: ";
        getline(cin, brand);

        cout << "Номер: ";
        getline(cin, number);

        cout << "Скорость (км/ч): ";
        cin >> speed;

        cout << "Базовая грузоподъемность (кг): ";
        cin >> capacity;

        if (type == 1) {
            base[i] = new Car(brand, number, speed, capacity);
        } else if (type == 2) {
            bool sidecar;
            cout << "Есть коляска? (1 - да, 0 - нет): ";
            cin >> sidecar;
            base[i] = new Motorbike(brand, number, speed, capacity, sidecar);
        } else {
            bool trailer;
            cout << "Есть прицеп? (1 - да, 0 - нет): ";
            cin >> trailer;
            base[i] = new Truck(brand, number, speed, capacity, trailer);
        }
    }

    // Вывод всей базы
    cout << "\n=== Вся база транспорта ===\n";
    for (int i = 0; i < n; i++) {
        base[i]->print();
    }

    // Поиск по грузоподъемности
    double minCap;
    cout << "\nВведите минимальную требуемую грузоподъемность (кг): ";
    cin >> minCap;

    cout << "\n=== Подходящий транспорт ===\n";
    bool found = false;
    for (int i = 0; i < n; i++) {
        if (base[i]->getCapacity() >= minCap) {
            base[i]->print();
            found = true;
        }
    }
    if (!found) {
        cout << "Подходящих машин не найдено.\n";
    }

    // Освобождение памяти
    for (int i = 0; i < n; i++) {
        delete base[i]; // удаляем каждый объект
    }
    delete[] base;      // удаляем сам массив указателей

    return 0;
}