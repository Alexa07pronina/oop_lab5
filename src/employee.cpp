#include "employee.hpp"
#include <utility>
#include <cmath>
#include <stdexcept>


Employee::Employee(std::string name, std::string department, double salary) : 
    name_(std::move(name)), department_(std::move(department)), salary_(salary) 
    {
        if (!std::isfinite(salary_) || salary_ < 0) throw std::invalid_argument("Invalid salary");
        alive_count_++;
    }

Employee::Employee(double salary): Employee("", "", salary) {}

Employee::Employee(const Employee& other): name_(other.name_), department_(other.department_), salary_(other.salary_)
{
    alive_count_++;
}

Employee::Employee(Employee&& other) noexcept : 
    name_(std::move(other.name_)), department_(std::move(other.department_)), salary_(other.salary_)
{
    alive_count_++;
}

Employee::~Employee(){
    alive_count_--;
}

std::ostream& operator<<(std::ostream& os, const Employee& employee) {
    os << employee.name_ << " " << employee.department_ << " " << employee.salary_;
    return os;
}