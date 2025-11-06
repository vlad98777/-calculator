#include <iostream>
#include <cmath>
#include <vector>
#include <string>
#include <stdexcept>
#include <memory>

using namespace std;

// Базовый класс для всех математических операций
class Operation {
public:
    virtual double execute(double a, double b = 0) = 0; // Выполнение операции
    virtual string getName() const = 0; // Получение имени операции
    virtual ~Operation() = default; // Виртуальный деструктор
};

// Класс для операции сложения
class Addition : public Operation {
public:
    double execute(double a, double b = 0) override {
        return a + b; // Сумма двух чисел
    }

    string getName() const override {
        return "Addition";
    }
};

// Класс для операции вычитания
class Subtraction : public Operation {
public:
    double execute(double a, double b = 0) override {
        return a - b; // Разность двух чисел
    }

    string getName() const override {
        return "Subtraction";
    }
};

// Класс для операции умножения
class Multiplication : public Operation {
public:
    double execute(double a, double b = 0) override {
        return a * b; // Произведение двух чисел
    }

    string getName() const override {
        return "Multiplication";
    }
};

// Класс для операции деления
class Division : public Operation {
public:
    double execute(double a, double b = 0) override {
        if (b == 0) { // Проверка деления на ноль
            throw runtime_error("Error: Division by zero!");
        }
        return a / b; // Частное двух чисел
    }

    string getName() const override {
        return "Division";
    }
};

// Класс для операции возведения в степень
class Power : public Operation {
public:
    double execute(double a, double b = 0) override {
        return pow(a, b); // Использование функции pow из cmath
    }

    string getName() const override {
        return "Power";
    }
};

// Класс для операции квадратного корня
class SquareRoot : public Operation {
public:
    double execute(double a, double b = 0) override {
        if (a < 0) { // Проверка отрицательного числа
            throw runtime_error("Error: Square root of negative number!");
        }
        return sqrt(a); // Использование функции sqrt из cmath
    }

    string getName() const override {
        return "Square Root";
    }
};

// Класс для операции факториала
class Factorial : public Operation {
public:
    double execute(double a, double b = 0) override {
        if (a < 0 || a != static_cast<int>(a)) { // Проверка целого неотрицательного числа
            throw runtime_error("Error: Factorial only for non-negative integers!");
        }

        double result = 1; // Инициализация результата
        for (int i = 2; i <= static_cast<int>(a); i++) { // Цикл от 2 до a
            result *= i; // Умножение результата на текущее число
        }
        return result; // Вычисленный факториал
    }

    string getName() const override {
        return "Factorial";
    }
};

// Класс для операции логарифма
class Logarithm : public Operation {
public:
    double execute(double a, double b = 0) override {
        if (a <= 0 || b <= 0 || b == 1) { // Проверка корректности аргументов
            throw runtime_error("Error: Invalid arguments for logarithm!");
        }
        return log(a) / log(b); // Логарифм по основанию b
    }

    string getName() const override {
        return "Logarithm";
    }
};

// Класс для операции синуса
class Sine : public Operation {
public:
    double execute(double a, double b = 0) override {
        return sin(a); // Синус угла в радианах
    }

    string getName() const override {
        return "Sine";
    }
};

// Класс для операции косинуса
class Cosine : public Operation {
public:
    double execute(double a, double b = 0) override {
        return cos(a); // Косинус угла в радианах
    }

    string getName() const override {
        return "Cosine";
    }
};

// Класс для операции вычисления процента
class Percentage : public Operation {
public:
    double execute(double a, double b = 0) override {
        return (a * b) / 100.0; // Процент от числа
    }

    string getName() const override {
        return "Percentage";
    }
};

// Основной класс калькулятора
class Calculator {
private:
    vector<unique_ptr<Operation>> operations; // Вектор умных указателей на операции
    double memory; // Переменная для хранения текущего результата

public:
    Calculator() : memory(0) { // Конструктор с инициализацией памяти
        initializeOperations(); // Вызов метода инициализации операций
    }

    void initializeOperations() { // Инициализация всех операций
        operations.push_back(make_unique<Addition>()); // Добавление операции сложения
        operations.push_back(make_unique<Subtraction>()); // Добавление операции вычитания
        operations.push_back(make_unique<Multiplication>()); // Добавление операции умножения
        operations.push_back(make_unique<Division>()); // Добавление операции деления
        operations.push_back(make_unique<Power>()); // Добавление операции возведения в степень
        operations.push_back(make_unique<SquareRoot>()); // Добавление операции квадратного корня
        operations.push_back(make_unique<Factorial>()); // Добавление операции факториала
        operations.push_back(make_unique<Logarithm>()); // Добавление операции логарифма
        operations.push_back(make_unique<Sine>()); // Добавление операции синуса
        operations.push_back(make_unique<Cosine>()); // Добавление операции косинуса
        operations.push_back(make_unique<Percentage>()); // Добавление операции процента
    }

    void displayMenu() const { // Отображение меню
        cout << "\n=== CALCULATOR ===" << endl; // Заголовок калькулятора
        cout << "Current memory: " << memory << "\n" << endl; // Отображение текущей памяти

        cout << "Available operations:" << endl; // Заголовок списка операций
        for (size_t i = 0; i < operations.size(); i++) { // Цикл по всем операциям
            cout << i + 1 << ". " << operations[i]->getName() << endl; // Номер и название операции
        }
        cout << "0. Exit" << endl; // Пункт для выхода
    }

    int getUserChoice() const { // Получение выбора пользователя
        int choice; // Переменная для хранения выбора
        cout << "\nChoose operation (0-" << operations.size() << "): "; // Запрос выбора операции
        cin >> choice; // Считывание выбора пользователя

        if (cin.fail()) { // Проверка некорректного ввода
            cin.clear(); // Сброс флагов ошибок
            cin.ignore(10000, '\n'); // Очистка буфера ввода
            throw runtime_error("Error: Invalid input!"); // Генерация исключения
        }

        return choice; // Возврат выбора пользователя
    }

    double getNumber(const string& prompt) const { // Получение числа от пользователя
        double number; // Переменная для хранения числа
        cout << prompt; // Вывод приглашения для ввода
        cin >> number; // Считывание числа

        if (cin.fail()) { // Проверка некорректного ввода
            cin.clear(); // Сброс флагов ошибок
            cin.ignore(10000, '\n'); // Очистка буфера ввода
            throw runtime_error("Error: Invalid number!"); // Генерация исключения
        }

        return number; // Возврат введенного числа
    }

    void performCalculation() { // Выполнение вычислений
        int choice = getUserChoice(); // Получение выбора пользователя

        if (choice == 0) { // Проверка выбора выхода
            cout << "Goodbye!" << endl; // Прощальное сообщение
            return; // Выход из метода
        }

        if (choice < 1 || choice > static_cast<int>(operations.size())) { // Проверка корректности выбора
            throw runtime_error("Error: Invalid operation choice!"); // Генерация исключения
        }

        Operation* selectedOperation = operations[choice - 1].get(); // Указатель на выбранную операцию
        double a, b = 0; // Переменные для операндов
        double result; // Переменная для результата

        try {
            if (choice == 6 || choice == 7 || choice == 9 || choice == 10) { // Проверка унарных операций
                a = getNumber("Enter number: "); // Запрос одного числа для унарных операций
                result = selectedOperation->execute(a); // Выполнение унарной операции
            }
            else { // Обработка бинарных операций
                a = getNumber("Enter first number: "); // Запрос первого числа
                b = getNumber("Enter second number: "); // Запрос второго числа
                result = selectedOperation->execute(a, b); // Выполнение бинарной операции
            }

            cout << "Result: " << result << endl; // Вывод результата
            memory = result; // Сохранение результата в память

        }
        catch (const exception& e) { // Обработка исключений
            cout << e.what() << endl; // Вывод сообщения об ошибке
        }
    }

    void run() { // Основной метод запуска калькулятора
        cout << "Welcome to Calculator!" << endl; // Приветственное сообщение

        while (true) { // Основной цикл работы калькулятора
            try {
                displayMenu(); // Отображение меню
                performCalculation(); // Выполнение вычисления

                cout << "\nContinue? (y/n): "; // Запрос на продолжение работы
                char continueChoice; // Переменная для хранения выбора
                cin >> continueChoice; // Считывание выбора

                if (continueChoice != 'y' && continueChoice != 'Y') { // Проверка выхода
                    cout << "Goodbye!" << endl; // Прощальное сообщение
                    break; // Выход из цикла
                }

            }
            catch (const exception& e) { // Обработка исключений в основном цикле
                cout << e.what() << endl; // Вывод сообщения об ошибке
            }
        }
    }
};

int main() { // Главная функция программы
    try {
        Calculator calculator; // Создание объекта калькулятора
        calculator.run(); // Запуск калькулятора
    }
    catch (const exception& e) { // Обработка критических исключений
        cerr << "Critical error: " << e.what() << endl; // Вывод сообщения об критической ошибке
        return 1; // Возврат кода ошибки
    }

    return 0; // Успешное завершение программы
}