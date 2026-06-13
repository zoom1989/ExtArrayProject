#include <iostream>
#include <cassert>
#include <stdexcept>
#include <typeinfo>
#include "ExtArray.h"

void test_empty_array()
{
    std::cout << "Test 1: Empty array via {}..." << std::endl;

    ExtArray<int> empty_arr({});
    assert(empty_arr.size() == 0);
    assert(empty_arr.mean() == 0.0);
    assert(empty_arr.median() == 0.0);

    auto mode = empty_arr.mode();
    assert(mode.second == 0);

    std::cout << "  OK!" << std::endl;
    std::cout << "Test 2: Empty array via constructor (0)..." << std::endl;

    ExtArray<double> empty_arr2(0);
    assert(empty_arr2.size() == 0);
    assert(empty_arr2.mean() == 0.0);
    assert(empty_arr2.median() == 0.0);

    auto mode2 = empty_arr2.mode();
    assert(mode2.second == 0);

    std::cout << "  OK!" << std::endl;
}

void test_mean_range()
{
    std::cout << "Test 3: mean() with valid range..." << std::endl;

    ExtArray<int> arr({ 10, 20, 30, 40, 50 });

    assert(arr.mean() == 30.0);
    assert(arr.mean(1, 4) == 30.0);
    assert(arr.mean(0, 3) == 20.0);
    assert(arr.mean(2, 5) == 40.0);

    std::cout << "  OK!" << std::endl;

    std::cout << "Test 4: mean() with invalid range (should throw exception)..." << std::endl;

    try {
        arr.mean(3, 2);
        assert(false);
    }
    catch (const std::invalid_argument&) {
        std::cout << "  Caught exception for start >= end" << std::endl;
    }

    try {
        arr.mean(0, 10);
        assert(false);
    }
    catch (const std::invalid_argument&) {
        std::cout << "  Caught exception for end > size" << std::endl;
    }

    try {
        arr.mean(2, 2);
        assert(false);
    }
    catch (const std::invalid_argument&) {
        std::cout << "  Caught exception for start == end" << std::endl;
    }

    std::cout << "  OK!" << std::endl;
}

void test_checkSum()
{
    std::cout << "Test 5: checkSum() with valid bool array..." << std::endl;

    ExtArray<bool> bool_arr({ true, false, true, true, false });
    assert(bool_arr.checkSum() == 3);

    std::cout << "  OK!" << std::endl;

    std::cout << "Test 6: checkSum() with valid int array (0 and 1 only)..." << std::endl;

    ExtArray<int> int_arr({ 1, 0, 1, 1, 0, 1 });
    assert(int_arr.checkSum() == 4);

    std::cout << "  OK!" << std::endl;

    std::cout << "Test 7: checkSum() with empty array..." << std::endl;

    ExtArray<int> empty_int({});
    assert(empty_int.checkSum() == 0);

    ExtArray<bool> empty_bool({});
    assert(empty_bool.checkSum() == 0);

    std::cout << "  OK!" << std::endl;

    std::cout << "Test 8: checkSum() with wrong type (should throw bad_typeid)..." << std::endl;

    ExtArray<double> double_arr({ 1.0, 2.0, 3.0 });
    try {
        double_arr.checkSum();
        assert(false);
    }
    catch (const std::bad_typeid&) {
        std::cout << "  Caught bad_typeid for double array" << std::endl;
    }

    ExtArray<std::string> str_arr({ "a", "b", "c" });
    try {
        str_arr.checkSum();
        assert(false);
    }
    catch (const std::bad_typeid&) {
        std::cout << "  Caught bad_typeid for string array" << std::endl;
    }

    std::cout << "  OK!" << std::endl;

    std::cout << "Test 9: checkSum() with invalid values (should throw logic_error)..." << std::endl;

    ExtArray<int> invalid_arr({ 1, 0, 2, 1, 3 });
    try {
        invalid_arr.checkSum();
        assert(false);
    }
    catch (const std::logic_error& e) {
        std::cout << "  Caught logic_error: " << e.what() << std::endl;
    }

    std::cout << "  OK!" << std::endl;
}

int main()
{
    test_empty_array();
    test_mean_range();
    test_checkSum();

    std::cout << "All tests passed!" << std::endl;
    return 0;
}