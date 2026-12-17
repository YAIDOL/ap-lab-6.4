#include "CppUnitTest.h"
#include <sstream>
#include "../Lab64I/Lab64I.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(UnitTest64I)
{
public:
    TEST_METHOD(CheckResult)
    {
        double x[] = {-8, 2, -1.5, 4, 0};
        Assert::AreEqual(0, MaxIndex(x, 5));
        int first = FirstPositive(x, 5);
        Assert::AreEqual(1, first);
        Assert::AreEqual(2.5, Sum(x, 5, first + 1));
        double result[5] = {};
        int j = 0;
        Group(x, 5, -1, 2, result, j, true);
        Group(x, 5, -1, 2, result, j, false);
        double expected[] = {2, -1.5, 0, -8, 4};
        for (int i = 0; i < 5; i++)
            Assert::AreEqual(expected[i], result[i]);
    }
};
