#include <iostream>
#include <locale>
#include <random>
#include <string>

using namespace std;

class Student {
protected:
    int vozrast;
    string facultet;
    string profil;
    int stipendiya;
public:
    Student() : vozrast(0), facultet(""), profil(""), stipendiya(0) {
        cout << "Создан конструктор класса Student без параметров!" << endl;
    }

    Student(int vozrast, string facultet, string profil, int stipendiya)
        : vozrast(vozrast), facultet(facultet), profil(profil), stipendiya(stipendiya) {
        cout << "Создан конструктор класса Student с параметрами!" << endl;
    }

    Student(const Student& stud)
        : vozrast(stud.vozrast), facultet(stud.facultet), profil(stud.profil), stipendiya(stud.stipendiya) {
        cout << "Создан конструктор класса Student с параметром-объектом того же класса!" << endl;
    }

    ~Student() {
        cout << "Был вызван деструктор конструктора родителя!" << endl;
        cout << "Данные в конструкторах: " << vozrast << ", " << facultet << ", " << profil << ", " << stipendiya << "; " << endl;
    }

    void displayInfo() {
        cout << "Студент: " << facultet << ", " << profil << ", возраст: " << vozrast << endl;
    }
};

class Group : public Student {
protected:
    string number_of_group;
public:
    Group() : Student(), number_of_group("") {
        cout << "Создан конструктор класса Group без параметров!" << endl;
    }

    Group(int vozrast, string facultet, string profil, int stipendiya, string number_of_group)
        : Student(vozrast, facultet, profil, stipendiya), number_of_group(number_of_group) {
        cout << "Создан конструктор класса Group с параметрами!" << endl;
    }

    Group(const Group& grop)
        : Student(grop), number_of_group(grop.number_of_group) {
        cout << "Создан конструктор класса Group с параметром-объектом того же класса!" << endl;
    }

    ~Group() {
        cout << "Был вызван деструктор конструктора в потомке!" << endl;
        cout << "Данные в конструкторах: " << vozrast << ", " << facultet << ", " << profil << ", " << stipendiya << ", " << number_of_group << "; " << endl;
    }

    // Переопределение метода
    void displayInfo() {
        Student::displayInfo(); // Вызов метода предка
        cout << "Группа: " << number_of_group << endl;
    }
};

int elbrus() {
    setlocale(LC_ALL, "Russian");
    cout << "Демонстрация работы с классами (наследование и переопределение методов)!" << endl;
    Group* object = new Group(20, "ИИМРТ", "Информационная безопасность", 4000, "ИБ-201");
    object->displayInfo(); // Вызов переопределенного метода
    delete object;
    return 0;
}