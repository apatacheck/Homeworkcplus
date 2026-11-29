#include <iostream>
#include <utility>   // нужно для std::move
#include <windows.h> // для русского текста

class Pizza {
private:
    char size = 'M'; // по умолчанию размер 'M'

public:
    // 1. Конструктор по умолчанию (= default)
    // Создаст пиццу с размером 'M'
    Pizza() = default;

    // Обычный конструктор (ставит 'S', 'M', 'L', а вместо ерунды — 'M')
    Pizza(char s) {
        if (s == 'S' || s == 'M' || s == 'L') {
            size = s;
        } else {
            size = 'M';
        }
        std::cout << "Создали пиццу: " << size << "\n";
    }

    // 2. Конструктор копирования (создаём новую пиццу как копию старой)
    Pizza(const Pizza& other) {
        size = other.size;
        std::cout << "Скопировали пиццу: " << size << "\n";
    }

    // 3. Конструктор перемещения (забираем размер у временной пиццы)
    Pizza(Pizza&& other) noexcept {
        size = other.size;
        other.size = 'M'; // у старой сбрасываем на 'M'
        std::cout << "Переместили пиццу: " << size << "\n";
    }

    // 4. Копирующий оператор присваивания (переписываем размер в УЖЕ существующую пиццу)
    Pizza& operator=(const Pizza& other) {
        size = other.size;
        std::cout << "Присвоили (копированием): " << size << "\n";
        return *this;
    }

    // 5. Оператор перемещения (переписываем размер в УЖЕ существующую пиццу из временной)
    Pizza& operator=(Pizza&& other) noexcept {
        size = other.size;
        other.size = 'M';
        std::cout << "Присвоили (перемещением): " << size << "\n";
        return *this;
    }

    // 6. Деструктор (срабатывает сам, когда пицца удаляется)
    ~Pizza() {
        std::cout << "Удалили пиццу: " << size << "\n";
    }

    // Метод, чтобы просто посмотреть размер
    char getSize() const {
        return size;
    }
};

// Отдельный маленький класс для примера с = delete (запрет)
class SecretPizza {
private:
    char size = 'L';
public:
    SecretPizza() = default;
    SecretPizza(const SecretPizza&) = delete; // ЗАПРЕЩАЕМ копировать эту пиццу!
    char getSize() const { return size; }
};

int main() {
    SetConsoleOutputCP(CP_UTF8);

    std::cout << "1. Создание пицц \n";
    Pizza p1;        
    Pizza p2('L');   
    Pizza p3('Z');    

    std::cout << "Размеры: " << p1.getSize() << ", " << p2.getSize() << ", " << p3.getSize() << "\n";

    std::cout << "\ 2. Копирование\n";
    Pizza p4(p2);     
    p1 = p2;          

    std::cout << "\n 3. Перемещение\n";
    Pizza p5(std::move(p2)); 
    p3 = std::move(p5);      

    std::cout << "\n4. Пример с = delete ---\n";
    SecretPizza sp1;
    // SecretPizza sp2(sp1);
    std::cout << "Секретная пицца: " << sp1.getSize() << "\n";
    return 0;
}