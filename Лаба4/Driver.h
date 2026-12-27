#pragma once

#include "Human.h"

class Driver : public Human
{
    std::string* categories; // категории (одним словом, например B,C) P.S. Аналогичная ситуация с human
    int* experience; // стаж вождения (лет)

public:
    Driver();
    Driver(double height, int age, std::string gender, std::string categories, int experience);
    Driver(const Driver& other);
    Driver(Driver&& other) noexcept;
    Driver& operator=(const Driver& other);
    Driver& operator=(Driver&& other) noexcept;
    ~Driver() override;
    void change(double height, int age, std::string gender, std::string categories, int experience);
    std::string getCategories() const;
    int getExperience() const;
    std::string ToString() const override;
    friend std::ostream& operator<<(std::ostream& out, const Driver& driver);
    friend std::istream& operator>>(std::istream& in, Driver& driver);
};