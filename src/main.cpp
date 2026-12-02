#include <iostream>
#include "employee.hpp"
#include "tree.hpp"
#include "criterion.hpp"
#include "selection.hpp"

int main() {
    EmployeeTree tree;

    tree.insert(Employee("Ivan", "IT", 100000));
    tree.insert(Employee("Anna", "HR", 70000));
    tree.insert(Employee("Maria", "IT", 130000));
    tree.insert(Employee("Petr", "Sales", 50000));
    tree.insert(Employee("Olga", "IT", 85000));
    tree.insert(Employee("Alex", "HR", 110000));
    tree.insert(Employee("Denis", "Sales", 150000));

    std::cout << "Tree size: " << tree.size() << '\n';
    std::cout << "Tree height: " << tree.height() << '\n';

    std::cout << "\nDuplicate insertion: " << tree.insert(Employee("Max", "IT", 100000)) << '\n';

    std::cout << "\nInorder:\n" << tree.inorder();
    std::cout << "\nReverse inorder:\n" << tree.reverse_inorder();

    std::cout << "\nSearch:\n";
    if (auto ptr = tree.find(Employee(85000)).lock())
        std::cout << *ptr << '\n';

    DepartmentCriterion criterion("IT");
    Selection selection = tree.select(criterion);

    std::cout << "\nIT employees:\n" << selection;

    std::cout << "\nAlive employees: " << Employee::get_alive_count() << '\n';

    std::cout << "\nErase: " << tree.erase(Employee(100000)) << '\n';

    std::cout << "\nSelection after erase:\n" << selection;
    std::cout << "\nTree after erase:\n" << tree.inorder();

    std::cout << "\nTree size: " << tree.size() << '\n';
    std::cout << "Alive employees: " << Employee::get_alive_count() << '\n';

    return 0;
}