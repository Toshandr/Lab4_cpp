#include "Human.h"

#include <sstream>

//конструктор с параметрами
Human::Human(double height, int age, std::string gender)
{
    this->height = new double(height);
    this->age = new int(age);
    this->gender = new std::string(gender);
}

//конструктор без параметров
Human::Human()
{
    height = new double(0);
    age = new int(0);
    gender = new std::string("");
}

//конструктор копирования
Human::Human(const Human& other)
{
    height = new double(*other.height);
    age = new int(*other.age);
    gender = new std::string(*other.gender);
}

//конструктор перемещения
Human::Human(Human&& other) noexcept
{
    height = other.height;
    age = other.age;
    gender = other.gender;

    other.height = nullptr;
    other.age = nullptr;
    other.gender = nullptr;
}

//оператор копирующего присваивания
Human& Human::operator=(const Human& other)
{
    if (this != &other)
    {
        *height = *other.height;
        *age = *other.age;
        *gender = *other.gender;
    }

    return *this;
}

//оператор перемещающего присваивания
Human& Human::operator=(Human&& other) noexcept
{
    if (this != &other)
    {
        if (height != nullptr) delete height; //удаляем старые значения
        if (age != nullptr) delete age;
        if (gender != nullptr) delete gender;

        height = other.height; //забираем значения у other
        age = other.age;
        gender = other.gender;

        other.height = nullptr; //у other обнуляем
        other.age = nullptr;
        other.gender = nullptr;
    }

    return *this;
}

//деструктор
Human::~Human()
{
    if (height != nullptr)delete height;
    if (age != nullptr) delete age;
    if (gender != nullptr)delete gender;
}

void Human::change(double height, int age, std::string gender)
{
    *this->height = height;
    *this->age = age;
    *this->gender = gender;
}

//геттеры: разыменовываем указатель и возвращаем значение
double Human::getHeight() const
{
    return *height;
}

int Human::getAge() const
{
    return *age;
}

std::string Human::getGender() const
{
    return *gender;
}

std::string Human::ToString() const
{
    std::ostringstream stream; //поток нужен, чтобы рост (double) вывелся без лишних нулей хз
    stream << "рост: " << *height << " см, возраст: " << *age << ", пол: " << *gender;
    return stream.str();
}

//перегрузка операции вывода
std::ostream& operator<<(std::ostream& out, const Human& human)
{
    out << *human.height << " " << *human.age << " " << *human.gender;
    return out;
}

//перегрузка операции ввода
std::istream& operator>>(std::istream& in, Human& human)
{
    //double height;
    //int age;
    //std::string gender;
    in >> *human.height >> *human.age >> *human.gender;
    human.change(*human.height, *human.age, *human.gender);
    return in;
}