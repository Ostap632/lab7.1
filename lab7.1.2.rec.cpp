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

// Рекурсивна функція одного проходу "бульбашки" по стовпцях
void SortStepRec(int** a, int rowCount, int colCount, int j)
{
    if (j >= colCount - 1) return; // базовий випадок: кінець стовпців

    if (NeedSwap(a, j, j + 1))     // перевірка, чи потрібно міняти місцями
        SwapCols(a, j, j + 1, rowCount);

    SortStepRec(a, rowCount, colCount, j + 1); // рекурсивний виклик для наступної пари
}

// Рекурсивна функція сортування стовпців (повторює проходи)
void SortColumns_Rec(int** a, int rowCount, int colCount, int pass = 0)
{
    if (pass >= colCount - 1) return; // базовий випадок: всі проходи виконані

    SortStepRec(a, rowCount, colCount - pass, 0); // один прохід по стовпцях

    SortColumns_Rec(a, rowCount, colCount, pass + 1); // рекурсивний виклик для наступного проходу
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

    // сортування стовпців рекурсивним способом
    SortColumns_Rec(a, rowCount, colCount);

    // виведення відсортованої матриці
    cout << "Sorted matrix (rec, keys: <- <- ->):" << endl;
    Print(a, rowCount, colCount);

    // звільнення пам’яті
    for (int i = 0; i < rowCount; i++)
        delete[] a[i];
    delete[] a;

    return 0;
}