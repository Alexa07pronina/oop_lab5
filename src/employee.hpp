#pragma once
#include <string>
#include <cstddef>
#include <ostream>

class Employee{
    private:
    std::string name_;
    std::string department_;
    double salary_;
    inline static std::size_t alive_count_ = 0;

    public:
    Employee(std::string name, std::string department, double salary);
    explicit Employee(double salary);
    Employee(const Employee& other);
    Employee(Employee&& other) noexcept;
    ~Employee();

    const std::string& get_name() const noexcept {return name_;}
    const std::string& get_department() const noexcept {return department_;}
    double get_salary() const noexcept {return salary_;}
    static std::size_t get_alive_count() noexcept{return alive_count_;}
    Employee& operator=(const Employee& other) = default;
    Employee& operator=(Employee&& other) noexcept = default;
    bool operator==(const Employee& other) const noexcept {return salary_ == other.salary_;}
    bool operator<(const Employee& other) const noexcept {return salary_ < other.salary_;}

    friend std::ostream& operator<<(std::ostream& os, const Employee& employee);

};