#include "Student.h"

//конструктор с параметрами
Student::Student(double height, int age, std::string gender, std::string faculty, int course, std::string group): Human(height, age, gender)
{
    this->faculty = new std::string(faculty);
    this->course = new int(course);
    this->group = new std::string(group);
}

//конструктор без параметров 
Student::Student()
{
    faculty = new std::string("");
    course = new int(0);
    group = new std::string("");
}

//конструктор копирования
Student::Student(const Student& other) : Human(other)
{
    faculty = new std::string(*other.faculty);
    course = new int(*other.course);
    group = new std::string(*other.group);
}

//конструктор перемещения
Student::Student(Student&& other) noexcept : Human(std::move(other))
{
    faculty = other.faculty;
    course = other.course;
    group = other.group;

    other.faculty = nullptr;
    other.course = nullptr;
    other.group = nullptr;
}

//оператор копирующего присваивания
Student& Student::operator=(const Student& other)
{
    if (this != &other)
    {
        Human::operator=(other); //присваиваем часть Human

        *faculty = *other.faculty;
        *course = *other.course;
        *group = *other.group;
    }

    return *this;
}

//оператор перемещающего присваивания
Student& Student::operator=(Student&& other) noexcept
{
    if (this != &other)
    {
       Human::operator=((Human&&)other); //перемещаем часть Human

        if (faculty != nullptr) delete faculty;
        if (course != nullptr) delete course;
        if (group != nullptr) delete group;

        faculty = other.faculty;
        course = other.course;
        group = other.group;

        other.faculty = nullptr;
        other.course = nullptr;
        other.group = nullptr;
    }

    return *this;
}

//деструктор: удаляем только свои поля, поля Human удалит ~Human() так как студент наследуется от человека 
Student::~Student()
{
    if (faculty != nullptr) delete faculty;
    if (course != nullptr) delete course;
    if (group != nullptr) delete group;
}

void Student::change(double height, int age, std::string gender, std::string faculty, int course, std::string group)
{
    Human::change(height, age, gender); //меняем часть Human

    *this->faculty = faculty;
    *this->course = course;
    *this->group = group;
}

std::string Student::getFaculty() const
{
    return *faculty;
}

int Student::getCourse() const
{
    return *course;
}

std::string Student::getGroup() const
{
    return *group;
}


std::string Student::ToString() const
{
    return Human::ToString() + ", факультет: " + *faculty + ", курс: " + std::to_string(*course) + ", группа: " + *group;
}

//вывод
std::ostream& operator<<(std::ostream& out, const Student& student)
{
    out << static_cast<const Human&>(student) << " " << *student.faculty << " " << *student.course << " " << *student.group;
    return out;
}

//ввод
std::istream& operator>>(std::istream& in, Student& student)
{
    in >> static_cast<Human&>(student); 
    in >> *student.faculty >> *student.course >> *student.group; 
    return in;
}