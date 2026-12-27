#pragma once

#include "Human.h"


class Student : public Human
{
    std::string* faculty;// факультет (одним словом)
    int* course;// курс
    std::string* group;// группа (одним словом)

public:
    Student();
    Student(double height, int age, std::string gender, std::string faculty, int course, std::string group);
    Student(const Student& other);
    Student(Student&& other) noexcept;
    Student& operator=(const Student& other);
    Student& operator=(Student&& other) noexcept;
    ~Student() override;
    void change(double height, int age, std::string gender, std::string faculty, int course, std::string group);
    std::string getFaculty() const;
    int getCourse() const;
    std::string getGroup() const;
    std::string ToString() const override;
    friend std::ostream& operator<<(std::ostream& out, const Student& student);
    friend std::istream& operator>>(std::istream& in, Student& student);
};