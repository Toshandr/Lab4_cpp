#pragma once

#include <iostream>
#include <string>

class Human
{
    double* height;// рост (см)
    int* age;// возраст
    std::string* gender;// пол (одним словом, например М или Ж или полностью) я сделал string так как русские буквы могут весить 2 байта в какой либо кодировке. Возможно я туплю но мне кажется это из за того что на русском мы должны хранить 2 таблицы кодов с английскими и с русскими. Могу ошибаться это предположение. Из 1 курса я не помню

public:
    Human();
    Human(double height, int age, std::string gender);
    Human(const Human& other);
    Human(Human&& other) noexcept;
    Human& operator=(const Human& other);
    Human& operator=(Human&& other) noexcept;
    virtual ~Human();
    void change(double height, int age, std::string gender);
    double getHeight() const;
    int getAge() const;
    std::string getGender() const;
    virtual std::string ToString() const;
    friend std::ostream& operator<<(std::ostream& out, const Human& human);
    friend std::istream& operator>>(std::istream& in, Human& human);
};