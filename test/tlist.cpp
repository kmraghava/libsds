#include <cassert>
#include <iostream>
#include "../include/linklist.hpp"

using namespace sds;

void test_empty_list() {
    linklist<int> l;
    assert(l.empty());
    assert(l.size() == 0);
    assert(l.begin() == l.end());
    std::cout << "test_empty_list passed\n";
}

void test_push_back() {
    linklist<int> l;
    l.push_back(1);
    assert(!l.empty());
    assert(l.size() == 1);
    assert(l.first() == 1);
    assert(l.last() == 1);
    l.push_back(2);
    assert(l.size() == 2);
    assert(l.last() == 2);
    std::cout << "test_push_back passed\n";
}

void test_push_front() {
    linklist<int> l;
    l.push_front(1);
    assert(l.size() == 1);
    assert(l.first() == 1);
    l.push_front(2);
    assert(l.size() == 2);
    assert(l.first() == 2);
    std::cout << "test_push_front passed\n";
}

void test_iterators() {
    linklist<int> l;
    l.push_back(1);
    l.push_back(2);
    l.push_back(3);
    auto it = l.begin();
    assert(*it == 1);
    ++it;
    assert(*it == 2);
    ++it;
    assert(*it == 3);
    ++it;
    assert(it == l.end());
    std::cout << "test_iterators passed\n";
}

void test_const_iterators() {
    linklist<int> l;
    l.push_back(1);
    l.push_back(2);
    const linklist<int>& cl = l;
    auto cit = cl.begin();
    assert(*cit == 1);
    ++cit;
    assert(*cit == 2);
    ++cit;
    assert(cit == cl.end());
    std::cout << "test_const_iterators passed\n";
}

void test_insert() {
    linklist<int> l;
    l.push_back(1);
    l.push_back(3);
    auto it = l.begin();
    ++it;  // points to 3
    l.insert(it, 2);
    assert(l.size() == 3);
    it = l.begin();
    assert(*it == 1);
    ++it;
    assert(*it == 2);
    ++it;
    assert(*it == 3);
    std::cout << "test_insert passed\n";
}

void test_remove() {
    linklist<int> l;
    l.push_back(1);
    l.push_back(2);
    l.push_back(3);
    auto it = l.begin();
    ++it;  // points to 2
    l.remove(it);
    assert(l.size() == 2);
    it = l.begin();
    assert(*it == 1);
    ++it;
    assert(*it == 3);
    std::cout << "test_remove passed\n";
}

void test_clear() {
    linklist<int> l;
    l.push_back(1);
    l.push_back(2);
    l.clear();
    assert(l.empty());
    assert(l.size() == 0);
    std::cout << "test_clear passed\n";
}

void test_copy_constructor() {
    linklist<int> l1;
    l1.push_back(1);
    l1.push_back(2);
    linklist<int> l2(l1);
    assert(l2.size() == 2);
    assert(l2.first() == 1);
    assert(l2.last() == 2);
    std::cout << "test_copy_constructor passed\n";
}

void test_assignment_operator() {
    linklist<int> l1;
    l1.push_back(1);
    l1.push_back(2);
    linklist<int> l2;
    l2 = l1;
    assert(l2.size() == 2);
    assert(l2.first() == 1);
    assert(l2.last() == 2);
    std::cout << "test_assignment_operator passed\n";
}

void test_edge_cases() {
    linklist<int> l;
    // Insert before begin
    auto it = l.begin();
    l.insert(it, 1);
    assert(l.size() == 1);
    assert(l.first() == 1);
    // Remove from empty
    l.clear();
    it = l.begin();
    l.remove(it);  // Should not crash
    assert(l.empty());
    std::cout << "test_edge_cases passed\n";
}

void test_list () {
    test_empty_list();
    test_push_back();
    test_push_front();
    test_iterators();
    test_const_iterators();
    test_insert();
    test_remove();
    test_clear();
    test_copy_constructor();
    test_assignment_operator();
    test_edge_cases();
    std::cout << "All tests passed!\n";
}
