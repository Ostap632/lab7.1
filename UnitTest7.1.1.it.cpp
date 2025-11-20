#include "pch.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest711it
{
	TEST_CLASS(UnitTest711it)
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

            // Функція для пошуку мінімального серед максимальних елементів у непарних стовпцях
            int FindMinOfMax_Iter(int** a, int rowCount, int colCount)
            {
                int result = INT_MAX;   // початкове значення (дуже велике число)
                bool found = false;     // прапорець, чи знайдено хоча б один максимум

                // проходимо по непарних стовпцях (індекси 0, 2, 4, ...)
                for (int j = 0; j < colCount; j += 2)
                {
                    int maxVal = a[0][j]; // початковий максимум у стовпці
                    for (int i = 1; i < rowCount; i++)
                        if (a[i][j] > maxVal)
                            maxVal = a[i][j]; // оновлюємо максимум

                    // шукаємо мінімальний серед знайдених максимумів
                    if (!found || maxVal < result)
                    {
                        result = maxVal;
                        found = true;
                    }
                }

                // якщо знайдено хоча б один максимум — повертаємо результат, інакше INT_MIN
                return found ? result : INT_MIN;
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

                // пошук мінімального серед максимумів у непарних стовпцях
                int res = FindMinOfMax_Iter(a, rowCount, colCount);
                cout << "Min of maxima on odd columns = " << res << endl;

                // звільнення пам’яті
                for (int i = 0; i < rowCount; i++)
                    delete[] a[i];
                delete[] a;

                return 0;
            }
		}
	};
}
