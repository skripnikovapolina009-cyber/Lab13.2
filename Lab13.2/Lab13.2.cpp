// Lab13.2.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
#include <iostream>
#include <fstream>
#include <cmath>

using namespace std;

// Функция приведения расширенной матрицы системы к ступенчатому виду методом Гаусса-Жордана
// Возвращает количество ненулевых строк после приведения (ранг матрицы системы)
// Входные данные:
//   a - расширенная матрица (размер m x (n+1))
//   m - количество уравнений
//   n - количество неизвестных
//   eps - точность для сравнения с нулем
int gaussJordan(double** a, int m, int n, double eps) {
    int rank = 0;
    int rows = m;
    int cols = n + 1; // включая столбец свободных членов

    for (int col = 0; col < n && rank < rows; ++col) {
        // Поиск строки с ненулевым элементом в текущем столбце, начиная с rank
        int pivotRow = -1;
        for (int i = rank; i < rows; ++i) {
            if (fabs(a[i][col]) > eps) {
                pivotRow = i;
                break;
            }
        }
        if (pivotRow == -1) continue; // столбец линейно зависим

        // Перестановка строк, чтобы ведущий элемент оказался на позиции rank
        if (pivotRow != rank) {
            swap(a[rank], a[pivotRow]);
        }

        // Нормировка строки rank: делим на ведущий элемент
        double pivot = a[rank][col];
        for (int j = col; j < cols; ++j) {
            a[rank][j] /= pivot;
        }

        // Обнуление всех остальных строк в текущем столбце
        for (int i = 0; i < rows; ++i) {
            if (i != rank && fabs(a[i][col]) > eps) {
                double factor = a[i][col];
                for (int j = col; j < cols; ++j) {
                    a[i][j] -= factor * a[rank][j];
                }
            }
        }
        ++rank;
    }
    return rank;
}

// Функция проверки совместности и наличия единственного решения
// Возвращает:
//   0 - система несовместна
//   1 - единственное решение
//   2 - бесконечно много решений
int checkSystem(double** a, int m, int n, double eps) {
    int rankA = gaussJordan(a, m, n, eps);
    int rankAug = rankA;

    // Проверка на несовместность: если есть строка вида 0 0 ... 0 | b (b != 0)
    for (int i = 0; i < m; ++i) {
        bool allZero = true;
        for (int j = 0; j < n; ++j) {
            if (fabs(a[i][j]) > eps) {
                allZero = false;
                break;
            }
        }
        if (allZero && fabs(a[i][n]) > eps) {
            return 0; // несовместна
        }
    }

    if (rankA == n) return 1; // единственное решение
    return 2; // бесконечно много решений
}

int main() {
    ifstream fin("input.txt");
    ofstream fout("output.txt");

    if (!fin) {
        cout << "Не удалось открыть файл input.txt" << endl;
        return 1;
    }

    int m, n;
    fin >> m >> n;

    // Выделение памяти под расширенную матрицу (m строк, n+1 столбцов)
    double** a = new double* [m];
    for (int i = 0; i < m; ++i) {
        a[i] = new double[n + 1];
    }

    // Чтение матрицы из файла
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            fin >> a[i][j];
        }
        fin >> a[i][n]; // свободный член
    }
    fin.close();

    const double eps = 1e-9;

    // Создаем копию матрицы для проверки (так как gaussJordan изменит исходную)
    double** copy = new double* [m];
    for (int i = 0; i < m; ++i) {
        copy[i] = new double[n + 1];
        for (int j = 0; j <= n; ++j) {
            copy[i][j] = a[i][j];
        }
    }

    int status = checkSystem(copy, m, n, eps);

    if (status == 0) {
        fout << "Система несовместна. Решений нет." << endl;
    }
    else if (status == 2) {
        fout << "Система имеет бесконечно много решений." << endl;
    }
    else {
        // Приводим матрицу к ступенчатому виду (уже приведена в checkSystem, но для надежности еще раз)
        gaussJordan(a, m, n, eps);

        fout << "Единственное решение системы:" << endl;
        for (int i = 0; i < n; ++i) {
            // Решение находится в последнем столбце
            // В ступенчатом виде каждая переменная соответствует своей строке
            // Но если n > m, то решение берем из первых n строк
            if (i < m) {
                fout << "x" << i + 1 << " = " << a[i][n] << endl;
            }
            else {
                fout << "x" << i + 1 << " = 0" << endl;
            }
        }
    }

    // Освобождение памяти
    for (int i = 0; i < m; ++i) {
        delete[] a[i];
        delete[] copy[i];
    }
    delete[] a;
    delete[] copy;

    fout.close();
    cout << "Результат записан в output.txt" << endl;

    return 0;
}