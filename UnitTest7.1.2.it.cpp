#include "pch.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest712it
{
	TEST_CLASS(UnitTest712it)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
#include <iostream>
#include <iomanip>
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

            // Функція для обміну двох стовпців місцями
            void SwapCols(int** a, int c1, int c2, int rowCount)
            {
                for (int i = 0; i < rowCount; i++)
                    swap(a[i][c1], a[i][c2]); // міняємо місцями елементи у рядку
            }

            // Функція для перевірки, чи потрібно міняти місцями два стовпці
            bool NeedSwap(int** a, int c1, int c2)
            {
                // Порівняння за ключами:
                // 1-й рядок: сортування за спаданням
                if (a[0][c1] < a[0][c2]) return true;
                if (a[0][c1] > a[0][c2]) return false;

                // 2-й рядок: сортування за спаданням
                if (a[1][c1] < a[1][c2]) return true;
                if (a[1][c1] > a[1][c2]) return false;

                // 3-й рядок: сортування за зростанням
                if (a[2][c1] > a[2][c2]) return true;

                return false; // якщо всі умови не виконані — не міняємо
            }

            // Ітераційна функція сортування стовпців матриці
            void SortColumns_Iter(int** a, int rowCount, int colCount)
            {
                // Алгоритм "бульбашкового сортування" для стовпців
                for (int i = 0; i < colCount - 1; i++)
                    for (int j = 0; j < colCount - i - 1; j++)
                        if (NeedSwap(a, j, j + 1)) // перевірка, чи потрібно міняти місцями
                            SwapCols(a, j, j + 1, rowCount);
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

                // створення та виведення початкової матриці
                Create(a, rowCount, colCount, Low, High);
                cout << "Initial matrix:" << endl;
                Print(a, rowCount, colCount);

                // сортування стовпців за заданими ключами
                SortColumns_Iter(a, rowCount, colCount);

                // виведення відсортованої матриці
                cout << "Sorted matrix (keys: <- <- ->):" << endl;
                Print(a, rowCount, colCount);

                // звільнення пам’яті
                for (int i = 0; i < rowCount; i++)
                    delete[] a[i];
                delete[] a;

                return 0;
            }
		}
	};
}
