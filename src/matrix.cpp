#include "matrix.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>

/**
 * @brief Создание новой матрицы с заданными размерами
 * @param rows Количество строк (должно быть > 0)
 * @param cols Количество столбцов (должно быть > 0)
 * @return Matrix Структура Matrix с выделенной памятью
 * @exception std::invalid_argument Если размеры не положительные
 * @exception std::bad_alloc Если не удалось выделить память
 */
Matrix create_matrix(int rows, int cols) {
    // 1. Проверка корректности размеров
    if (rows <= 0 || cols <= 0) {
        throw std::invalid_argument("Matrix dimensions must be positive integers");
    }

    Matrix mat;
    mat.rows = rows;
    mat.cols = cols;

    // 2. Выделение памяти для массива указателей
    mat.data = new double*[rows];
    if (mat.data == nullptr) {
        throw std::bad_alloc();
    }

    // 3. Выделение памяти для каждой строки
    for (int i = 0; i < rows; i++) {
        mat.data[i] = new double[cols];
        if (mat.data[i] == nullptr) {
            // Освобождаем уже выделенную память при ошибке
            for (int j = 0; j < i; j++) {
                delete[] mat.data[j];
            }
            delete[] mat.data;
            throw std::bad_alloc();
        }

        // 4. Инициализация нулями
        for (int j = 0; j < cols; j++) {
            mat.data[i][j] = 0.0;
        }
    }

    return mat;
}
/**
 * @brief Вычисление суммы всех элементов матрицы
 * @param m Матрица для вычисления суммы
 * @return double Сумма всех элементов
 */
double matrix_sum(Matrix m) {
    if (m.data == nullptr || m.rows <= 0 || m.cols <= 0) {
        return 0.0;
    }
    
    double sum = 0.0;
    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            sum += m.data[i][j];
        }
    }
    return sum;
}


/**
 * @brief Освобождение памяти, занятой матрицей
 * @param m Матрица, память которой нужно освободить
 */
void free_matrix(Matrix m) {
    // 1. Проверка на nullptr - защита от двойного освобождения
    if (m.data == nullptr) {
        return;
    }

    // 2. Освобождение памяти каждой строки
    for (int i = 0; i < m.rows; i++) {
        if (m.data[i] != nullptr) {
            delete[] m.data[i];
            m.data[i] = nullptr;
        }
    }

    // 3. Освобождение массива указателей
    delete[] m.data;

    // 4. Обнуление структуры
    m.data = nullptr;
    m.rows = 0;
    m.cols = 0;
}

/**
 * @brief Сложение двух матриц
 * @param a Первая матрица
 * @param b Вторая матрица
 * @return Matrix Результирующая матрица
 * @exception std::invalid_argument Если размеры матриц не совпадают
 */
Matrix matrix_add(Matrix a, Matrix b) {
    if (a.rows != b.rows || a.cols != b.cols) {
        throw std::invalid_argument("Matrix dimensions must match for addition");
    }

    Matrix result = create_matrix(a.rows, a.cols);

    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < a.cols; j++) {
            result.data[i][j] = a.data[i][j] + b.data[i][j];
        }
    }

    return result;
}

/**
 * @brief Умножение двух матриц
 * @param a Первая матрица (размер M×N)
 * @param b Вторая матрица (размер N×K)
 * @return Matrix Результирующая матрица (размер M×K)
 * @exception std::invalid_argument Если количество столбцов A не равно количеству строк B
 */
Matrix matrix_multiply(Matrix a, Matrix b) {
    if (a.cols != b.rows) {
        throw std::invalid_argument("Number of columns in A must equal number of rows in B");
    }

    Matrix result = create_matrix(a.rows, b.cols);

    for (int i = 0; i < a.rows; i++) {
        for (int j = 0; j < b.cols; j++) {
            result.data[i][j] = 0.0;
            for (int k = 0; k < a.cols; k++) {
                result.data[i][j] += a.data[i][k] * b.data[k][j];
            }
        }
    }

    return result;
}

/**
 * @brief Транспонирование матрицы
 * @param m Исходная матрица
 * @return Matrix Транспонированная матрица
 */
Matrix matrix_transpose(Matrix m) {
    Matrix result = create_matrix(m.cols, m.rows);

    for (int i = 0; i < m.rows; i++) {
        for (int j = 0; j < m.cols; j++) {
            result.data[j][i] = m.data[i][j];
        }
    }

    return result;
}

/**
 * @brief Создание матрицы из одномерного массива
 * @param data Указатель на одномерный массив данных
 * @param rows Количество строк
 * @param cols Количество столбцов
 * @return Matrix Новая матрица с данными из массива
 */
Matrix matrix_from_array(double* data, int rows, int cols) {
    Matrix mat = create_matrix(rows, cols);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            mat.data[i][j] = data[i * cols + j];
        }
    }

    return mat;
}

/**
 * @brief Вывод матрицы в консоль в форматированном виде
 * @param m Матрица для вывода
 */
void print_matrix(Matrix m) {
    // 1. Проверка валидности матрицы
    if (m.data == nullptr || m.rows <= 0 || m.cols <= 0) {
        std::cout << "[Empty matrix]" << std::endl;
        return;
    }

    // 2. Настройка формата вывода
    std::cout << std::fixed << std::setprecision(2);

    // 3. Вывод матрицы
    for (int i = 0; i < m.rows; i++) {
        std::cout << "[";
        for (int j = 0; j < m.cols; j++) {
            std::cout << std::setw(6) << m.data[i][j];
            if (j < m.cols - 1) {
                std::cout << " ";
            }
        }
        std::cout << "]" << std::endl;
    }
}

