#include <gtest/gtest.h>
#include <utility>
#include <initializer_list>
#include <stdexcept>

#include "employee.hpp"
#include "tree.hpp"
#include "criterion.hpp"
#include "selection.hpp"

static EmployeeTree make_tree() {
    EmployeeTree tree;

    tree.insert(Employee("Ivan", "IT", 100000));
    tree.insert(Employee("Anna", "HR", 70000));
    tree.insert(Employee("Maria", "IT", 130000));
    tree.insert(Employee("Petr", "Sales", 50000));
    tree.insert(Employee("Olga", "IT", 85000));
    tree.insert(Employee("Alex", "HR", 110000));
    tree.insert(Employee("Denis", "Sales", 150000));

    return tree;
}


static void check_keys(
    const Selection& selection,
    std::initializer_list<double> keys) 
{
    ASSERT_EQ(selection.size(), keys.size());

    std::size_t i = 0;

    for (double key : keys) {
        auto ptr = selection[i++].lock();
        ASSERT_TRUE(ptr);
        EXPECT_DOUBLE_EQ(ptr->get_salary(), key);
    }
}

TEST(TreeTest, InsertAndDuplicate) {
    EmployeeTree tree;

    EXPECT_EQ(tree.size(), 0u);

    EXPECT_TRUE(tree.insert(Employee("Ivan", "IT", 100000)));
    EXPECT_EQ(tree.size(), 1u);

    EXPECT_FALSE(tree.insert(Employee("Anna", "HR", 100000)));
    EXPECT_EQ(tree.size(), 1u);
}

TEST(TreeTest, FindExisting) {
    auto tree = make_tree();

    auto ptr = tree.find(Employee(85000)).lock();

    ASSERT_TRUE(ptr);
    EXPECT_EQ(ptr->get_name(), "Olga");
    EXPECT_EQ(ptr->get_department(), "IT");
    EXPECT_DOUBLE_EQ(ptr->get_salary(), 85000);
}


TEST(TreeTest, FindMissing) {
    auto tree = make_tree();

    EXPECT_TRUE(tree.find(Employee(99999)).expired());
}


TEST(TreeTest, FindDeleted) {
    auto tree = make_tree();

    ASSERT_TRUE(tree.erase(Employee(50000)));
    EXPECT_TRUE(tree.find(Employee(50000)).expired());
}


TEST(TreeTest, Height) {
    EmployeeTree tree;

    EXPECT_EQ(tree.height(), 0u);

    tree.insert(Employee("Ivan", "IT", 100000));
    EXPECT_EQ(tree.height(), 1u);

    tree.insert(Employee("Anna", "HR", 70000));
    EXPECT_EQ(tree.height(), 2u);

    tree.insert(Employee("Petr", "Sales", 50000));
    EXPECT_EQ(tree.height(), 3u);
}


TEST(TreeTest, Inorder) {
    auto tree = make_tree();

    check_keys(tree.inorder(), {50000, 70000, 85000, 100000, 110000, 130000, 150000});
}


TEST(TreeTest, ReverseInorder) {
    auto tree = make_tree();

    check_keys(tree.reverse_inorder(), {150000, 130000, 110000, 100000, 85000, 70000, 50000});
}

TEST(TreeTest, EraseLeaf) {
    auto tree = make_tree();

    ASSERT_TRUE(tree.erase(Employee(50000)));

    EXPECT_EQ(tree.size(), 6u);

    check_keys(tree.inorder(), {70000, 85000, 100000, 110000, 130000, 150000});
}

TEST(TreeTest, EraseOneChild) {
    auto tree = make_tree();

    ASSERT_TRUE(tree.erase(Employee(50000)));
    ASSERT_TRUE(tree.erase(Employee(70000)));

    EXPECT_EQ(tree.size(), 5u);

    check_keys(tree.inorder(), {85000, 100000, 110000, 130000, 150000});
}


TEST(TreeTest, EraseTwoChildren) {
    auto tree = make_tree();

    tree.insert(Employee("Max", "IT", 120000));

    auto deleted = tree.find(Employee(100000));
    auto successor = tree.find(Employee(110000));

    ASSERT_TRUE(tree.erase(Employee(100000)));

    EXPECT_EQ(tree.size(), 7u);
    EXPECT_TRUE(deleted.expired());
    EXPECT_FALSE(successor.expired());

    EXPECT_EQ(successor.lock(),
              tree.find(Employee(110000)).lock());

    check_keys(tree.inorder(), {50000, 70000, 85000, 110000, 120000, 130000, 150000});
}

TEST(TreeTest, EraseMissing) {
    auto tree = make_tree();

    EXPECT_FALSE(tree.erase(Employee(99999)));
    EXPECT_EQ(tree.size(), 7u);

    check_keys(tree.inorder(), {50000, 70000, 85000, 100000, 110000, 130000, 150000});
}

TEST(CriterionTest, DepartmentSelection) {
    auto tree = make_tree();

    DepartmentCriterion criterion("IT");
    Selection selection = tree.select(criterion);

    check_keys(selection, {85000, 100000, 130000});

    for (std::size_t i = 0; i < selection.size(); i++) {
        auto ptr = selection[i].lock();

        ASSERT_TRUE(ptr);
        EXPECT_EQ(ptr->get_department(), "IT");
    }
}


TEST(CriterionTest, EmptySelection) {
    auto tree = make_tree();

    DepartmentCriterion criterion("Unknown");
    Selection selection = tree.select(criterion);

    EXPECT_TRUE(selection.empty());
    EXPECT_EQ(selection.size(), 0u);
}

TEST(CriterionTest, DifferentCriteria) {
    auto tree = make_tree();

    DepartmentCriterion department("HR");
    AllCriterion all;

    check_keys(tree.select(department),
        {70000, 110000});

    check_keys(tree.select(all), {50000, 70000, 85000, 100000, 110000, 130000, 150000});
}


TEST(CriterionTest, TreeUnchanged) {
    auto tree = make_tree();

    auto size = tree.size();
    auto height = tree.height();

    Selection before = tree.inorder();

    DepartmentCriterion criterion("IT");
    Selection selected = tree.select(criterion);

    Selection after = tree.inorder();

    EXPECT_EQ(selected.size(), 3u);
    EXPECT_EQ(tree.size(), size);
    EXPECT_EQ(tree.height(), height);

    ASSERT_EQ(before.size(), after.size());

    for (std::size_t i = 0; i < before.size(); i++) {
        EXPECT_EQ(before[i].lock(), after[i].lock());
    }
}

TEST(SelectionTest, Copy) {
    auto tree = make_tree();

    DepartmentCriterion criterion("IT");

    Selection original = tree.select(criterion);
    Selection copy(original);

    Selection assigned;
    assigned = original;

    check_keys(copy, {85000, 100000, 130000});
    check_keys(assigned, {85000, 100000, 130000});

    copy.push_back(tree.find(Employee(50000)));

    EXPECT_EQ(original.size(), 3u);
    EXPECT_EQ(copy.size(), 4u);

    original.push_back(tree.find(Employee(70000)));

    check_keys(original, {85000, 100000, 130000, 70000});
    check_keys(copy, {85000, 100000, 130000, 50000});

    ASSERT_TRUE(tree.erase(Employee(100000)));

    EXPECT_TRUE(original[1].expired());
    EXPECT_TRUE(copy[1].expired());
    EXPECT_TRUE(assigned[1].expired());

    EXPECT_EQ(original.size(), 4u);
    EXPECT_EQ(copy.size(), 4u);
    EXPECT_EQ(assigned.size(), 3u);
}


TEST(SelectionTest, Move) {
    auto tree = make_tree();

    DepartmentCriterion criterion("IT");

    Selection original = tree.select(criterion);
    Selection moved(std::move(original));

    EXPECT_TRUE(original.empty());
    EXPECT_EQ(original.capacity(), 0u);

    check_keys(moved, {85000, 100000, 130000});

    Selection assigned;
    assigned = std::move(moved);

    EXPECT_TRUE(moved.empty());
    EXPECT_EQ(moved.capacity(), 0u);

    check_keys(assigned, {85000, 100000, 130000});
}

TEST(SelectionTest, ExpiredAfterErase) {
    auto tree = make_tree();

    DepartmentCriterion criterion("IT");
    Selection selection = tree.select(criterion);

    ASSERT_EQ(selection.size(), 3u);

    ASSERT_TRUE(tree.erase(Employee(100000)));

    EXPECT_EQ(selection.size(), 3u);

    EXPECT_FALSE(selection[0].expired());
    EXPECT_TRUE(selection[1].expired());
    EXPECT_FALSE(selection[2].expired());
}


TEST(EmployeeTest, AliveCount) {
    EXPECT_EQ(Employee::get_alive_count(), 0u);

    {
        auto tree = make_tree();

        EXPECT_EQ(Employee::get_alive_count(), 7u);

        DepartmentCriterion criterion("IT");
        Selection selection = tree.select(criterion);

        EXPECT_EQ(Employee::get_alive_count(), 7u);
        ASSERT_TRUE(tree.erase(Employee(100000)));
        EXPECT_EQ(Employee::get_alive_count(), 6u);
    }

    EXPECT_EQ(Employee::get_alive_count(), 0u);
}

TEST(TreeTest, Move) {
    auto original = make_tree();

    auto ptr = original.find(Employee(85000));

    EmployeeTree moved(std::move(original));

    EXPECT_EQ(original.size(), 0u);
    EXPECT_EQ(original.height(), 0u);
    EXPECT_EQ(moved.size(), 7u);
    EXPECT_FALSE(ptr.expired());

    EmployeeTree assigned;

    assigned.insert(Employee("Max", "HR", 40000));
    auto old = assigned.find(Employee(40000));

    assigned = std::move(moved);

    EXPECT_EQ(moved.size(), 0u);
    EXPECT_EQ(moved.height(), 0u);
    EXPECT_EQ(assigned.size(), 7u);

    EXPECT_TRUE(old.expired());
    EXPECT_FALSE(ptr.expired());

    check_keys(assigned.inorder(), {50000, 70000, 85000, 100000, 110000, 130000, 150000});
}


TEST(SelectionTest, IndexOutOfRange) {
    Selection empty;

    EXPECT_THROW(empty[0], std::out_of_range);

    auto tree = make_tree();
    Selection selection = tree.inorder();

    EXPECT_THROW(selection[selection.size()], std::out_of_range);
}