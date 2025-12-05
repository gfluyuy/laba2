#include <string>
#include <iostream>
#include <clocale>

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
		cout << "Был вызван деструктор конструктора родителя!" << endl;
		cout << "Данные в конструкторах: " << vozrast << ", " << facultet << ", " << profil << ", " << stipendiya << "; " << endl;
	}

	//добавляем геттер и сеттер для демонстрации доступа к protected атрибуту stipendiya (для теста копирования и композиции)
	int get_stipendiya() {
		return stipendiya;
	}
	void set_stipendiya(int new_stip) {
		stipendiya = new_stip;
	}
};

class Zachetka {
protected:
	Student* s1;
	Student* s2;
	Student* s3;
	Student* s4;
public:
	Zachetka() {
		cout << "Создан конструктор класса Zachetka без параметров!" << endl;
		s1 = new Student;
		s2 = new Student;
		s3 = new Student;
		s4 = new Student;

	}
	Zachetka(int vozrast, string facultet, string profil, int stipendiya) {
		cout << "Создан конструктор класса Zachetka с параметрами!" << endl;
		this->s1 = new Student(vozrast, facultet, profil, stipendiya);
		this->s2 = new Student(vozrast, facultet, profil, stipendiya);
		this->s3 = new Student(vozrast, facultet, profil, stipendiya);
		this->s4 = new Student(vozrast, facultet, profil, stipendiya);
	}
	Zachetka(const Zachetka& z) {
		cout << "Создан конструктор класса Zachetka с параметром-объектом того же класса!" << endl;
		s1 = new Student(*(z.s1));
		s2 = new Student(*(z.s2));
		s3 = new Student(*(z.s3));
		s4 = new Student(*(z.s4));
	}
	~Zachetka() {
		cout << "Был вызван деструктор класса Zachetka!" << endl;
		delete s1;
		delete s2;
		delete s3;
		delete s4;
	}

	//добавляем метод для теста копирования (изменение атрибута через сеттер)
	void change_stipend(int new_stip) {
		s1->set_stipendiya(new_stip); //изменяем в первом объекте через сеттер (protected доступ через public метод)
	}

	//добавляем метод для вывода stipend (для демонстрации в тесте)
	void show_stipend() {
		cout << "Стипендия в s1: " << s1->get_stipendiya() << endl;
	}
};

//добавляем класс для композиции без указателя (атрибут - прямой объект Student, не указатель)
class EmbeddedZachetka {
private:
	Student embedded_s1; //композиция: прямой объект, не указатель (уничтожается автоматически с родителем)
public:
	EmbeddedZachetka() : embedded_s1() { //инициализация в списке
		cout << "Создан конструктор EmbeddedZachetka без параметров (embedded_s1 создан автоматически в списке)!" << endl;
	}
	EmbeddedZachetka(int vozrast, string facultet, string profil, int stipendiya) : embedded_s1(vozrast, facultet, profil, stipendiya) { //инициализация в списке
		cout << "Создан конструктор EmbeddedZachetka с параметрами (embedded_s1 инициализирован в списке)!" << endl;
	}
	EmbeddedZachetka(const EmbeddedZachetka& ez) : embedded_s1(ez.embedded_s1) { //копирование: создает копию embedded
		cout << "Создан конструктор EmbeddedZachetka копированием (embedded_s1 скопирован)!" << endl;
	}
	~EmbeddedZachetka() {
		cout << "Был вызван деструктор EmbeddedZachetka (embedded_s1 уничтожается автоматически, без delete)!" << endl;
	}

	//метод для показа разницы (вывод значения из embedded через геттер)
	void show_embedded() {
		cout << "Значение в embedded_s1: " << embedded_s1.get_stipendiya() << endl; //доступ через геттер (protected)
	}

	//метод для изменения в embedded (для теста копирования объектов)
	void change_embedded_stipend(int new_stip) {
		embedded_s1.set_stipendiya(new_stip); //изменяем через сеттер
	}
};

//тест различий в композиции и копирования объекта
void test_composition_and_copy() {
	cout << "\nКомпозиция с указателем (Zachetka):" << endl;
	Zachetka* z1 = new Zachetka(20, "ИИМРТ", "Программирование", 7000);
	Zachetka* z2 = new Zachetka(*z1); //копирование: deep copy (новые Student*)
	z1->show_stipend(); //показываем до
	z2->show_stipend();
	z1->change_stipend(8000); //изменяем в оригинале
	z1->show_stipend(); //показываем после
	z2->show_stipend();
	cout << "После изменения в z1: stipend в z2 не изменился (deep copy)!" << endl;
	delete z1;
	delete z2;

	cout << "\nКомпозиция без указателя (EmbeddedZachetka):" << endl;
	EmbeddedZachetka ez1(21, "ИИМРТ", "Кибербезопасность", 7500); //создание: ctor Student вызван в списке, embedded живет столько же, сколько ez1
	ez1.show_embedded(); //показываем
	EmbeddedZachetka ez2 = ez1; //копирование объекта: deep copy (новый Student внутри ez2)
	ez1.change_embedded_stipend(8500); //изменяем в оригинале
	ez1.show_embedded(); //показываем после
	ez2.show_embedded();
	cout << "//разница: нет new/delete, автоматическое управление, но копирование создает дубликат (не shared)" << endl;
}


int ui() {
	setlocale(LC_ALL, "Russian");
	cout << "Демонстрация работы с композицией и копированием!" << endl;
	Zachetka* s1 = new Zachetka;
	Zachetka* s2 = new Zachetka(*s1);
	delete s1;
	delete s2;

	//добавляем тесты
	test_composition_and_copy();

	return 0;
}