#include <iostream>
#include <cmath>
#include <stdexcept>
#include <string>
#include <Windows.h>
using namespace std;

// Лабораторна робота № 7, Механізм обробки виключень С++, виконав Доровских Д.О.
// Усі функції реалізуються в чотирьох варіантах:
// • без специфікації виключень;
// • зі специфікацією throw();
// • с конкретною специфікацією з відповідним стандартним виключенням;
// • специфікація із власним реалізованим виключенням.
// 
// Власне виключення повинне бути реалізоване в трьох варіантах: як порожній клас, 
// як незалежний клас із полями - параметрами функції, 
// як спадкоємець від стандартного виключення з полями.
// Перехоплення й обробкувиключень повинна виконувати головна функція.

// Власні виключення:
// Порожній клас
class EmptyFractionException {};

// Незалежний клас із полями-параметрами функції
class ParamFractionException {
private:
    int numerator;
    int denominator;
    string reason;
public:
    ParamFractionException(int num, int den, const string& r)
        : numerator(num), denominator(den), reason(r) {
    }

    int getNumerator() const { return numerator; }
    int getDenominator() const { return denominator; }
    string getReason() const { return reason; }
};

// Спадкоємець від стандартного виключення з полями
class CustomFractionException : public std::invalid_argument {
private:
    int numerator;
    int denominator;
public:
    CustomFractionException(int num, int den, const string& message)
        : std::invalid_argument(message), numerator(num), denominator(den) {}

    int getNumerator() const { return numerator; }
    int getDenominator() const { return denominator; }
};

// Обчислення цілої частини неправильного дробу:
// Без специфікації виключень
int getIntegerPart_NoSpec(int numerator, int denominator) {
    if (denominator == 0 || abs(numerator) < abs(denominator)) {
        throw EmptyFractionException();
    }
    return numerator / denominator;
}

// Зі специфікацією throw()
int getIntegerPart_ThrowEmpty(int numerator, int denominator) throw() {
    if (denominator == 0 || abs(numerator) < abs(denominator)) {
        return 0;
    }
    return numerator / denominator;
}

// З конкретною специфікацією з відповідним стандартним виключенням
int getIntegerPart_StdSpec(int numerator, int denominator) throw(std::invalid_argument, std::domain_error) {
    if (denominator == 0) {
        throw std::invalid_argument("Ділити на нуль не можна!");
    }
    if (abs(numerator) < abs(denominator)) {
        throw std::domain_error("Дріб є правильним (чисельник менший за знаменник по модулю)!");
    }
    return numerator / denominator;
}

// Специфікація з власним реалізованим виключенням (ParamFractionException/CustomFractionException)
int getIntegerPart_CustomSpec(int numerator, int denominator) throw(CustomFractionException, ParamFractionException) {
    if (denominator == 0) {
        throw CustomFractionException(numerator, denominator, "Ділити на нуль не можна!");
    }
    if (abs(numerator) < abs(denominator)) {
        throw ParamFractionException(numerator, denominator, "Дріб є правильним (чисельник менший за знаменник по модулю)!");
    }
    return numerator / denominator;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    cout << "Лабораторна робота №7: Механізм обробки виключень C++\nВаріант 10: обчислення цілої частини неправильного дробу\n";
    cout << "\nУспішне обчислення (17/5):\n";
    try {
        int res = getIntegerPart_NoSpec(17, 5);
        cout << "Дріб 17/5 = " << res << "\n";
    }
    catch (...) {
        cout << "Перехоплено невідоме виключення!\n";
    }

    cout << "\nПерехоплення порожнього класу:\n";
    try {
        cout << "Дріб (7/0): ";
        getIntegerPart_NoSpec(7, 0);
    }
    catch (const EmptyFractionException&) {
        cout << "Перехоплено EmptyFractionException (помилкові параметри дробу)!\n";
    }
    try {
        cout << "Дріб (3/8 (правильний дріб)): ";
        getIntegerPart_NoSpec(3, 8);
    }
    catch (const EmptyFractionException&) {
        cout << "Перехоплено EmptyFractionException (дріб не є неправильним)!\n";
    }

    cout << "\nСпецифікація throw():\n";
    int resThrow = getIntegerPart_ThrowEmpty(5, 0);
    cout << "Результат для (5/0) при throw(): " << resThrow << "\n";
    cout << "\nПерехоплення стандартних виключень:\n";
    try {
        getIntegerPart_StdSpec(10, 0);
    }
    catch (const std::invalid_argument& e) {
        cout << "Перехоплено std::invalid_argument: " << e.what() << "\n";
    }
    try {
        getIntegerPart_StdSpec(2, 5);
    }
    catch (const std::domain_error& e) {
        cout << "Перехоплено std::domain_error: " << e.what() << "\n";
    }

    cout << "\nПерехоплення власних класів-виключень з полями:\n";
    try {
        getIntegerPart_CustomSpec(15, 0);
    }
    catch (const CustomFractionException& e) {
        cout << "Перехоплено CustomFractionException (спадкоємець std::invalid_argument):\n";
        cout << "   Повідомлення: " << e.what() << "\n";
        cout << "   Передано дріб: " << e.getNumerator() << "/" << e.getDenominator() << "\n";
    }
    try {
        getIntegerPart_CustomSpec(4, 9);
    }
    catch (const ParamFractionException& e) {
        cout << "Перехоплено ParamFractionException (незалежний клас):\n";
        cout << "   Причина: " << e.getReason() << "\n";
        cout << "   Передано дріб: " << e.getNumerator() << "/" << e.getDenominator() << "\n";
    }
    return 0;
}