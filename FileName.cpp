#include <iostream>
#include <cmath>
#include <stdexcept>
#include <Windows.h>
using namespace std;


class EmptyException {};


class ParamException {
public:
    double a, b;
    ParamException(double a, double b) : a(a), b(b) {}
};

class MyException : public invalid_argument {
    double a, b;
public:
    MyException(double a, double b)
        : invalid_argument(" Некоректні параметри трикутника"), a(a), b(b) {
    }

    void info() const {
        cout << " Передані параметри: A=" << a << "  B=" << b << endl;
    }
};


double calculateAngle(double a, double b) {
    double c = sqrt(a * a + b * b);
    return asin(a / c);
}



double angleNoSpec(double a, double b) {
    if (a <= 0 || b <= 0)
        throw invalid_argument(" A та B повинні бути додатними числами");
    return calculateAngle(a, b);
}


double angleThrowEmpty(double a, double b) throw() {
    if (a <= 0 || b <= 0) {
        throw EmptyException();   
    }
    return calculateAngle(a, b);
}


double angleThrowStd(double a, double b) throw(invalid_argument) {
    if (a <= 0 || b <= 0) {
        throw invalid_argument(" Параметри трикутника мусять бути > 0");
    }
    return calculateAngle(a, b);
}

double angleThrowCustom(double a, double b) throw(MyException) {
    if (a <= 0 || b <= 0)
        throw MyException(a, b);
    return calculateAngle(a, b);
}


int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    double A , B ;
    cout << "Введіть катет А: " << endl;
    cin >> A;
    cout << "Введіть катет В" << endl;
    cin >> B;

    try {
        cout << "1) Без специфікації: " << angleNoSpec(A, B) << endl;
    }
    catch (exception& e) {
        cout << " Перехоплено стандартне виключення: " << e.what() << endl;
    }

    try {
        cout << "2) Специфікація throw(): " << angleThrowEmpty(A, B) << endl;
    }
    catch (EmptyException&) {
        cout << " Перехоплено EmptyException (порожній клас)\n";
    }

    try {
        cout << "3) Специфікація throw(std): " << angleThrowStd(A, B) << endl;
    }
    catch (invalid_argument& e) {
        cout << " Перехоплено invalid_argument: " << e.what() << endl;
    }

    try {
        cout << "4) Специфікація throw(MyException): " << angleThrowCustom(A, B) << endl;
    }
    catch (MyException& e) {
        cout << " Перехоплено MyException: " << e.what() << endl;
        e.info();
    }

    cout << "\nПрограма завершила роботу.\n";
    return 0;
}

