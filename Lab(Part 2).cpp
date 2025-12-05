#include <iostream>
#include <clocale>
#include <random>

using namespace std;

//создаем класс
class Student {
protected:
	int vozrast;
	string facultet;
	string profil;
	int stipendiya;
public:
	Student() { //создаем конструкторы
		cout << "Создан конструктор класса Student без параметров!" << endl;
		vozrast = 0;
		facultet = "";
		profil = "";
		stipendiya = 0;
	}
	Student(int vozrast, string facultet, string profil, int stipendiya) {
		cout << "Создан конструктор класса Student с параметрами!" << endl;
		this->vozrast = vozrast;
		this->facultet = facultet;
		this->profil = profil;
		this->stipendiya = stipendiya;
	}
	Student(const Student& stud) {
		cout << "Создан конструктор класса Student с параметром-объектом того же класса!" << endl;
		vozrast = stud.vozrast;
		facultet = stud.facultet;
		profil = stud.profil;
		stipendiya = stud.stipendiya;
	}
	~Student() { //создаем деструктор
		cout << "Был вызван деструктор конструктора!" << endl;
		cout << "Данные в конструкторах: " << vozrast << ", " << facultet << ", " << profil << ", " << stipendiya << "; " << endl;
	}
	//создадим методы
	void uvelichenie_stipendii_and_birthday(int dvozrast, int dstipendiya) {
		vozrast = vozrast + dvozrast;
		stipendiya = stipendiya + dstipendiya;
		cout << "Ура! Студенту исполнилось " << vozrast << " и в честь этого стипендия стала " << stipendiya << " рублей!" << endl;
	}
	void EGE_in_Computer_Sciense();

	//добавляем геттер и сеттер для демонстрации доступа к protected атрибуту через public методы (для теста копирования указателя)
	int get_vozrast() {
		return vozrast;
	}
	void set_vozrast(int new_vozrast) {
		vozrast = new_vozrast;
	}
};

//добавляем класс для демонстрации private атрибутов (показываем ошибку доступа)
class TestPrivate {
private:
	int secret_value; //private атрибут, недоступен извне
public:
	TestPrivate() {
		cout << "Создан конструктор TestPrivate без параметров!" << endl;
		secret_value = 42; //инициализация внутри
	}
	void show_secret() { //метод для показа private атрибута
		cout << "Private значение: " << secret_value << endl;
	}
	//попытка прямого доступа закомментирована для демонстрации ошибки компиляции
	//secret_value = 100; //ошибка: private атрибут недоступен
};

void Student::EGE_in_Computer_Sciense() {
	random_device rd;
	mt19937 gen(rd());
	uniform_int_distribution<>dist(44, 100);
	cout << "Студент написал ЕГЭ по информатике на " << dist(gen) << " балла/ов!" << endl;
}

//добавляем тест копирования указателя (показываем, что изменение через один влияет на другой; используем геттер/сеттер для доступа к protected)
void test_copy_pointer() {
	Student* ptr1 = new Student(19, "ИИМРТ", "Программирование", 6000);
	Student* ptr2 = ptr1; //копируем указатель
	cout << "До изменения: ptr1->get_vozrast() = " << ptr1->get_vozrast() << endl;
	ptr1->set_vozrast(21); //изменяем через ptr1 (через сеттер)
	cout << "После изменения через ptr1: ptr2->get_vozrast() = " << ptr2->get_vozrast() << " (тот же объект!)" << endl;
	delete ptr1; //удаляем, ptr2 тоже "висит" на удаленном
}


int sans() {
	setlocale(LC_ALL, "Russian");
	cout << "Демонстрация работы с классами (создание/удаление динамических объектов, создание объектов с помощью различных \nконструкторов, проверка доступности атрибутов и методов, реализация методов сразу в определении или после определения)!" << endl;
	Student* s = new Student;
	Student* s2 = new Student(20, "ИИМРТ", "Информационная безопасность", 4000);
	Student* s3 = new Student(*s2);
	//s->vozrast = 10; //при private, protected обратится к свойству объекта и присвоить значение не получится 
	Student* s4 = new Student(22, "ИИМРТ", "Прикладная информатика", 2000);
	s4->uvelichenie_stipendii_and_birthday(1, 6000); //используем метод объекте s4
	s4->EGE_in_Computer_Sciense();

	////добавляем тест private и копирования указателя
	cout << "\nТест private атрибутов:" << endl;
	TestPrivate tp;
	tp.show_secret(); //работает через метод
	//tp.secret_value = 100; //раскомментировать для ошибки компиляции (private недоступен)

	cout << "\nТест копирования указателя:" << endl;
	test_copy_pointer();

	//для того чтобы увидеть работу деструкторов надо собственноручно через delete удалять
	delete s;
	delete s2;
	delete s3;
	delete s4;

	return 0;
}