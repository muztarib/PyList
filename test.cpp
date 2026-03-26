#define CATCH_CONFIG_MAIN
#include "include/catch.hpp"
#include "include/Box.h"
#include "include/PyList.h"
#include <string>

struct Person {
    std::string name;
    int age;

    bool operator<(const Person& other) const {
        if (name != other.name) return name < other.name;
        return age < other.age;
    }
};

std::ostream& operator<<(std::ostream& os, const Person& p) {
    return os << "Person(" << p.name << ", " << p.age << ")";
}

// -------------------- TEST CASES --------------------

TEST_CASE("Append and len") {
    PyList lst;
    lst.append(10);
    lst.append(std::string("hello"));
    lst.append(3.14);

    REQUIRE(lst.len() == 3);
}

TEST_CASE("Count occurrences") {
    PyList lst;
    lst.append(5);
    lst.append(5);
    lst.append(7);

    REQUIRE(lst.count(5) == 2);
    REQUIRE(lst.count(7) == 1);
    REQUIRE(lst.count(10) == 0);
}

TEST_CASE("Extend and operator+") {
    PyList a, b;
    a.append(1);
    a.append(2);
    b.append(3);

    a.extend(b);
    REQUIRE(a.len() == 3);

    PyList c = a + b;
    REQUIRE(c.len() == 4);
}

TEST_CASE("Index and setitem") {
    PyList lst;
    lst.append(42);
    lst.append(99);

    REQUIRE(lst.index(42) == 0);
    REQUIRE(lst.index(99) == 1);

    lst.setitem(1, 100);
    REQUIRE(lst[1]->as<int>() == 100);

    REQUIRE_THROWS_AS(lst.index(123), std::runtime_error);
}

TEST_CASE("Insert element") {
    PyList lst;
    lst.append(1);
    lst.append(3);
    lst.insert(1, 2);

    REQUIRE(lst.len() == 3);
    REQUIRE(lst[1]->as<int>() == 2);
}

TEST_CASE("Pop elements") {
    PyList lst;
    lst.append(1);
    lst.append(2);
    lst.append(3);

    auto last = lst.pop();
    REQUIRE(last->as<int>() == 3);
    REQUIRE(lst.len() == 2);

    auto first = lst.pop(0);
    REQUIRE(first->as<int>() == 1);

    REQUIRE_THROWS_AS(lst.pop(10), std::out_of_range);
}

TEST_CASE("Remove element") {
    PyList lst;
    lst.append(10);
    lst.append(20);
    lst.append(30);

    lst.remove(20);
    REQUIRE(lst.len() == 2);
    REQUIRE_FALSE(lst.contains(20));

    REQUIRE_THROWS_AS(lst.remove(100), std::runtime_error);
}

TEST_CASE("Reverse and sort") {
    PyList lst;
    lst.append(3);
    lst.append(1);
    lst.append(2);

    lst.reverse();
    REQUIRE(lst[0]->as<int>() == 2);

    lst.sort();
    REQUIRE(lst[0]->as<int>() == 1);
    REQUIRE(lst[1]->as<int>() == 2);
    REQUIRE(lst[2]->as<int>() == 3);
}

TEST_CASE("Clear and copy") {
    PyList lst;
    lst.append(1);
    lst.append(2);

    PyList copy = lst.copy();
    REQUIRE(copy.len() == 2);

    lst.clear();
    REQUIRE(lst.len() == 0);
    REQUIRE(copy.len() == 2); // independent copy
}

TEST_CASE("Contains method") {
    PyList lst;
    lst.append(42);
    REQUIRE(lst.contains(42));
    REQUIRE_FALSE(lst.contains(99));
}

TEST_CASE("Operator[] access") {
    PyList lst;
    lst.append(std::string("abc"));
    REQUIRE(lst[0]->as<std::string>() == "abc");
    REQUIRE_THROWS_AS(lst[1], std::out_of_range);
}

TEST_CASE("Slice method") {
    PyList lst;
    lst.append(1);
    lst.append(2);
    lst.append(3);
    lst.append(4);

    PyList sub = lst.slice(1, 3);
    REQUIRE(sub.len() == 2);
    REQUIRE(sub[0]->as<int>() == 2);
    REQUIRE(sub[1]->as<int>() == 3);

    PyList neg = lst.slice(-3, -1);
    REQUIRE(neg.len() == 2);
    REQUIRE(neg[0]->as<int>() == 2);
    REQUIRE(neg[1]->as<int>() == 3);
}

TEST_CASE("Stack push/pop_stack") {
    PyList lst;
    lst.push(10);
    lst.push(20);

    REQUIRE(lst.pop_stack()->as<int>() == 20);
    REQUIRE(lst.pop_stack()->as<int>() == 10);

    REQUIRE_THROWS_AS(lst.pop_stack(), std::out_of_range);
}

TEST_CASE("Queue enqueue/dequeue") {
    PyList lst;
    lst.enqueue(std::make_shared<Boxed<int>>(1));
    lst.enqueue(std::make_shared<Boxed<int>>(2));

    REQUIRE(lst.dequeue()->as<int>() == 1);
    REQUIRE(lst.dequeue()->as<int>() == 2);

    REQUIRE_THROWS_AS(lst.dequeue(), std::out_of_range);
}

TEST_CASE("Custom Person type") {
    PyList lst;
    lst.append(Person{"Alice", 30});
    lst.append(Person{"Bob", 25});

    REQUIRE(lst.len() == 2);
    REQUIRE(lst[0]->as<Person>().name == "Alice");

    lst.sort();
    REQUIRE(lst[0]->as<Person>().name == "Alice");
    REQUIRE(lst[1]->as<Person>().name == "Bob");
}
