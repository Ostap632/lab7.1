#include "pch.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest711rec
{
	TEST_CLASS(UnitTest711rec)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
#include <iostream>
#include <iomanip>
#include <climits>
#include <cstdlib>
#include <ctime>
            using namespace std;

            // Функція для створення матриці та заповнення випадковими числами
            void Create(int** a, int rowCount, int colCount, int Low, int High)
            {
                for (int i = 0; i < rowCount; i++)
                    for (int j = 0; j < colCount; j++)
                        a[i][j] = Low + rand() % (High - Low + 1); // випадкове число в діапазоні [Low, High]
            }

            // Функція для виведення матриці на екран
            void Print(int** a, int rowCount, int colCount)
            {
                cout << endl;
                for (int i = 0; i < rowCount; i++)
                {
                    for (int j = 0; j < colCount; j++)
                        cout << setw(5) << a[i][j]; // форматований вивід елементів
                    cout << endl;
                }
                cout << endl;
            }

            // Рекурсивна функція для пошуку максимального елемента у стовпці
            int MaxInColumnRec(int** a, int row, int col, int rowCount)
            {
                if (row == rowCount - 1) // базовий випадок: останній рядок
                    return a[row][col];

                int m = MaxInColumnRec(a, row + 1, col, rowCount); // рекурсивний виклик для наступного рядка
                return (a[row][col] > m ? a[row][col] : m); // повертаємо максимум
            }

            // Рекурсивна функція для пошуку мінімального серед максимумів у непарних стовпцях
            int FindMinRec(int** a, int col, int rowCount, int colCount)
            {
                if (col >= colCount) // базовий випадок: вийшли за межі стовпців
                    return INT_MAX;

                int maxCol = MaxInColumnRec(a, 0, col, rowCount); // максимум у поточному стовпці
                int next = FindMinRec(a, col + 2, rowCount, colCount); // рекурсивний виклик для наступного непарного стовпця

                return (maxCol < next ? maxCol : next); // повертаємо мінімальний серед максимумів
            }

            // Обгортка для пошуку мінімального серед максимумів у непарних стовпцях
            int FindMinOfMax_Rec(int** a, int rowCount, int colCount)
            {
                int res = FindMinRec(a, 0, rowCount, colCount);
                return (res == INT_MAX ? INT_MIN : res); // якщо не знайдено — повертаємо INT_MIN
            }

            int main()
            {
                srand(time(NULL)); // ініціалізація генератора випадкових чисел

                int rowCount = 6;   // кількість рядків
                int colCount = 9;   // кількість стовпців
                int Low = -21, High = 24; // діапазон випадкових чисел

                // виділення пам’яті для матриці
                int** a = new int* [rowCount];
                for (int i = 0; i < rowCount; i++)
                    a[i] = new int[colCount];

                // створення та виведення матриці
                Create(a, rowCount, colCount, Low, High);
                cout << "Matrix:" << endl;
                Print(a, rowCount, colCount);

                // пошук мінімального серед максимумів у непарних стовпцях (рекурсивно)
                int res = FindMinOfMax_Rec(a, rowCount, colCount);
                cout << "Min of maxima on odd columns = " << res << endl;

                // звільнення пам’яті
                for (int i = 0; i < rowCount; i++)
                    delete[] a[i];
                delete[] a;

                return 0;

		}
	};
}
