#include <iostream>
#include <clocale>

using namespace std;

class Student {
public:
    int vozrast;
    string facultet;
    string profil;
    int stipendiya;

    Student() : vozrast(0), facultet(""), profil(""), stipendiya(0) {
        cout << "Создан конструктор класса Student без параметров!" << endl;
    }

    Student(int vozrast, string facultet, string profil, int stipendiya) : vozrast(vozrast), facultet(facultet), profil(profil), stipendiya(stipendiya) {
        cout << "Создан конструктор класса Student с параметрами!" << endl;
    }

    Student(const Student& stud) : vozrast(stud.vozrast), facultet(stud.facultet), profil(stud.profil), stipendiya(stud.stipendiya) {
        cout << "Создан конструктор класса Student с параметром-объектом того же класса!" << endl;
    }

    ~Student() {
        cout << "Был вызван деструктор конструктора!" << endl;
        cout << "Данные в конструкторах: " << vozrast << ", " << facultet << ", " << profil << ", " << stipendiya << "; " << endl;
    }
};

int sushka() {
    setlocale(LC_ALL, "Russian");
    cout << "Демонстрация работы с классами!" << endl;
    Student s;
    Student s2(20, "ИИМРТ", "Информационная безопасность", 7000);
    Student s3(s2);
    return 0;
}