#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_7_3_rec.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace RecMatrixTests
{
    TEST_CLASS(RecursiveMatrixTests)
    {
    public:

        double** CreateMatrix(int rows, int cols)
        {
            double** a = new double* [rows];
            for (int i = 0; i < rows; i++)
                a[i] = new double[cols];
            return a;
        }

        void DeleteMatrix(double** a, int rows)
        {
            for (int i = 0; i < rows; i++)
                delete[] a[i];
            delete[] a;
        }

        TEST_METHOD(Test_SumRowRecursive)
        {
            double** a = CreateMatrix(1, 3);

            a[0][0] = 2;
            a[0][1] = 4;
            a[0][2] = 6;

            double sum = SumRowRecursive(a, 0, 3);
            Assert::AreEqual(12.0, sum, 0.0001);

            DeleteMatrix(a, 1);
        }

        TEST_METHOD(Test_CountRowsRecursive)
        {
            double** a = CreateMatrix(2, 2);

            a[0][0] = 1; a[0][1] = 1; // avg = 1
            a[1][0] = 5; a[1][1] = 5; // avg = 5

            int count = Part2_CountRowsRecursive(a, 2, 2, 3.0);

            Assert::AreEqual(1, count);

            DeleteMatrix(a, 2);
        }

        TEST_METHOD(Test_TransformRecursive)
        {
            double** a = CreateMatrix(2, 2);

            a[0][0] = 2; a[0][1] = 1;
            a[1][0] = 4; a[1][1] = 3;

            Part1_TransformRecursive(a, 2, 2);

            Assert::AreEqual(1.0, a[0][0], 0.0001);
            Assert::AreEqual(0.0, a[1][0], 0.0001);

            DeleteMatrix(a, 2);
        }
    };
}
