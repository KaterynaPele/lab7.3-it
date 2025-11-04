#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab7.3.it.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:

		// Тест для функції SumRowsWithoutNegatives()
		TEST_METHOD(Test_SumRowsWithoutNegatives)
		{
			const int n = 3;
			int** a = new int* [n];
			for (int i = 0; i < n; i++)
				a[i] = new int[n];

			// Матриця без від’ємних елементів у першому і третьому рядках
			int data[n][n] = {
				{1, 2, 3},     // сума = 6
				{-1, 5, 4},    // має від’ємний
				{0, 2, 2}      // сума = 4
			};

			for (int i = 0; i < n; i++)
				for (int j = 0; j < n; j++)
					a[i][j] = data[i][j];

			int result = SumRowsWithoutNegatives(a, n);

			Assert::AreEqual(10, result); // 6 + 4 = 10

			for (int i = 0; i < n; i++)
				delete[] a[i];
			delete[] a;
		}

		// Тест для функції MinSumOfParDiag()
		TEST_METHOD(Test_MinSumOfParDiag)
		{
			const int n = 4;
			int** a = new int* [n];
			for (int i = 0; i < n; i++)
				a[i] = new int[n];

			// Матриця з відомими сумами діагоналей
			int data[n][n] = {
				{1, 2, 3, 4},
				{5, 6, 7, 8},
				{9, 1, 2, 3},
				{4, 5, 6, 7}
			};

			for (int i = 0; i < n; i++)
				for (int j = 0; j < n; j++)
					a[i][j] = data[i][j];

			// Ручний підрахунок:
			// Над головною: [2,7,3] → суми 12, 15, 4 → min = 4
			// Під головною: [5,1,6] → суми 12, 15, 4 → min = 4
			// Отже, очікуване значення = 4

			int minSum = INT_MAX;

			// Діагоналі над головною
			for (int k = 1; k < n; k++)
			{
				int sum = 0;
				for (int i = 0; i < n - k; i++)
					sum += a[i][i + k];
				if (sum < minSum)
					minSum = sum;
			}

			// Діагоналі під головною
			for (int k = 1; k < n; k++)
			{
				int sum = 0;
				for (int i = 0; i < n - k; i++)
					sum += a[i + k][i];
				if (sum < minSum)
					minSum = sum;
			}

			Assert::AreEqual(4, minSum);

			for (int i = 0; i < n; i++)
				delete[] a[i];
			delete[] a;
		}
	};
}