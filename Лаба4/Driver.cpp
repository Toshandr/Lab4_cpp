#include "Driver.h"

//конструктор с параметрами 
Driver::Driver(double height, int age, std::string gender, std::string categories, int experience) : Human(height, age, gender)
{
    this->categories = new std::string(categories);
    this->experience = new int(experience);
}

//конструктор без параметров 
Driver::Driver()
{
    categories = new std::string("");
    experience = new int(0);
}

//конструктор копирования
Driver::Driver(const Driver& other) : Human(other)
{
    categories = new std::string(*other.categories);
    experience = new int(*other.experience);
}

//конструктор перемещения
Driver::Driver(Driver&& other) noexcept : Human(std::move(other))
{
    categories = other.categories;
    experience = other.experience;

    other.categories = nullptr;
    other.experience = nullptr;
}

//оператор копирующего присваивания
Driver& Driver::operator=(const Driver& other)
{
    if (this != &other)
    {
        Human::operator=(other); //присваиваем часть Human

        *categories = *other.categories;
        *experience = *other.experience;
    }

    return *this;
}

//оператор перемещающего присваивания
Driver& Driver::operator=(Driver&& other) noexcept
{
    if (this != &other)
    {
        

        if (categories != nullptr) delete categories;
        if (experience != nullptr) delete experience;

        categories = other.categories;
        experience = other.experience;

        other.categories = nullptr;
        other.experience = nullptr;
    }

    return *this;
}

//деструктор: удаляем только свои поля, поля Human удалит ~Human()
Driver::~Driver()
{
    if (categories != nullptr) delete categories;
    if (experience != nullptr) delete experience;
}

void Driver::change(double height, int age, std::string gender, std::string categories, int experience)
{
    Human::change(height, age, gender); //меняем часть Human

    *this->categories = categories;
    *this->experience = experience;
}

std::string Driver::getCategories() const
{
    return *categories;
}

int Driver::getExperience() const
{
    return *experience;
}

std::string Driver::ToString() const
{
    return Human::ToString() + ", категории: " + *categories + ", стаж вождения: " + std::to_string(*experience) + " лет";
}

//вывод
std::ostream& operator<<(std::ostream& out, const Driver& driver)
{
    out << static_cast<const Human&>(driver) << " " << *driver.categories << " " << *driver.experience;
    return out;
}

//ввод
std::istream& operator>>(std::istream& in, Driver& driver)
{
    in >> static_cast<Human&>(driver);
    in >> *driver.categories >> *driver.experience; 
    return in;
}