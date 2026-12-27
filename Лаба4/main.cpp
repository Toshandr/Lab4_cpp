#include <iostream>
#include <sstream>
#include <cstdlib>

#include "Human.h"
#include "Student.h"
#include "Driver.h"

using namespace std;

int main()
{
    system("chcp 65001");

    Human human(175.5, 30, "М");
    Student student(171.5, 19, "М", "ПММ", 2, "ПМИ-3");
    Driver driver(182.3, 45, "М", "B,C", 20);

    cout << "Информация (ToString):" << endl;
    cout << "Человек: " << human.ToString() << endl;
    cout << "Студент: " << student.ToString() << endl;
    cout << "Водитель: " << driver.ToString() << endl << endl;

    cout << "Вывод через <<:" << endl;
    cout << human << endl;
    cout << student << endl;
    cout << driver << endl << endl;

    // Проверка: что вывели, то и можем ввести обратно
    stringstream buffer;
    buffer << student << endl << driver << endl;

    Student studentFromStream;
    Driver driverFromStream;
    buffer >> studentFromStream >> driverFromStream;

    cout << "Прочитано из потока:" << endl;
    cout << studentFromStream.ToString() << endl;
    cout << driverFromStream.ToString() << endl << endl;

    // Копирование и перемещение
    Student copyStudent(student);
    cout << "Копия студента: " << copyStudent.ToString() << endl;

    Student movedStudent(move(copyStudent));
    cout << "Перемещённый студент: " << movedStudent.ToString() << endl << endl;

    Human* people[2] = { new Student(student), new Driver(driver) };

    cout << "Через указатели на Human:" << endl;
    cout << people[0]->ToString() << endl;
    cout << people[1]->ToString() << endl;

    delete people[0];
    delete people[1];

    // Ввод с клавиатуры: можно скопировать вывод выше и вставить
    cout << endl << "Введите студента (рост возраст пол факультет курс группа):" << endl;
    Student inputStudent;
    cin >> inputStudent;

    cout << "Введённый студент: " << inputStudent << endl;

    cout << endl << "Введите водителя (рост возраст пол категории стаж):" << endl;
    Driver inputDriver;
    cin >> inputDriver;

    cout << "Введённый водитель: " << inputDriver << endl;

    return 0;
}