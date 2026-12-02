#pragma once
#include <string>
#include <utility>

#include "employee.hpp"

class Criterion {
    public:
    virtual ~Criterion() = default;
    virtual bool matches (const Employee& employee) const = 0;
};

class AllCriterion : public Criterion {
    public:
    bool matches (const Employee& ) const override {return true;}
};

class DepartmentCriterion : public Criterion {
    private:
    std::string department_;

    public:
    explicit DepartmentCriterion(std::string department) : department_(std::move(department)) {}
    bool matches (const Employee& employee) const override {return employee.get_department() == department_;}

};