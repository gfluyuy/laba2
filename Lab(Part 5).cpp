#include <iostream>
#include <string>

using namespace std;

class Student {
private:
    int pasport_data; // private поле для демонстрации
protected:
    int vozrast;
    string facultet;
public:
    string profil;
    int stipendiya;

    Student() : pasport_data(0), vozrast(0), facultet(""), profil(""), stipendiya(0) {
        cout << "Создан конструктор класса Student без параметров!" << endl;
    }

    Student(int secret, int vozrast, string facultet, string profil, int stipendiya)
        : pasport_data(secret), vozrast(vozrast), facultet(facultet), profil(profil), stipendiya(stipendiya) {
        cout << "Создан конструктор класса Student с параметрами!" << endl;
    }

    // Метод для доступа к private полю
    int getPassportData() { return pasport_data; }
    void setPassportData(int passp) { pasport_data = passp; }

    void display() {
        cout << "Student: " << facultet << ", " << profil << endl;
    }
};

class Group : public Student {
private:
    string number_of_group;
public:
    Group() : Student(), number_of_group("") {}

    Group(int secret, int vozrast, string facultet, string profil, int stipendiya, string number)
        : Student(secret, vozrast, facultet, profil, stipendiya), number_of_group(number) {
    }

    void display() {
        cout << "Group: " << number_of_group << ", Facultet: " << facultet << endl;
        // pasport_data - недоступен здесь (private в родителе)
        // но vozrast и facultet доступны (protected в родителе)
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    cout << "=== Демонстрация оставшихся элементов: модификаторы доступа, копирования,\nразмещения объектов в переменных разных типов присваивания ===" << endl;

    cout << "\n1. Демонстрация модификаторов доступа:" << endl;
    Student s(80005, 22, "ИИМРТ", "Информационная безопасность", 7000);
    // s.passport_data = 87006635; // Ошибка: private поле
    // s.vozrast = 21; // Ошибка: protected поле
    s.profil = "Компьютерные науки"; // OK: public поле
    s.setPassportData(88003535); // OK: через public метод
    cout << "Данные паспорта: " << s.getPassportData() << endl;

    cout << "\n2. Демонстрация копирования объектов и указателей:" << endl;
    Student a(90909, 21, "ИХЗЧС", "Химия", 1500);
    Student b = a; // Копирование объекта
    b.profil = "Логистика"; // Изменяется только b
    cout << "a.profil = " << a.profil << ", b.profil = " << b.profil << endl;

    Student* p1 = new Student(1090111, 22, "ИИГУ", "История", 2500);
    Student* p2 = p1; // Копирование указателя
    p2->profil = "Документоведение"; // Изменяется общий объект!
    cout << "p1->profil = " << p1->profil << ", p2->profil = " << p2->profil << endl;
    delete p1;
    // p2 указывает на удаленную память!

    cout << "\n3. Демонстрация размещения в переменных разных типов:" << endl;
    Student* basePtr = new Group(6767699, 23, "ИПЧ", "Биология", 3500, "БИО-101");
    basePtr->display(); // Вызовется метод Student::display()
    // basePtr->number_of_group; // Ошибка: недоступно через указатель на базовый класс

    cout << "\n4. Демонстрация присваивания:" << endl;
    Student x(867686, 24, "Медицинский", "Лечебное дело", 4500);
    Student y(344432, 25, "ИИГУ", "Исламоведение", 5500);
    cout << "До присваивания: x.profil = " << x.profil << ", y.profil = " << y.profil << endl;
    y = x; // Присваивание объектов
    y.profil = "Физическая культура";
    cout << "После присваивания: x.profil = " << x.profil << ", y.profil = " << y.profil << endl;

    return 0;
}