#ifndef MATRIX_H
#define MATRIX_H

/**
 * @brief Структура для представления матрицы
 */
typedef struct {
    double** data;  // Указатель на двумерный массив данных
    int rows;       // Количество строк в матрице
    int cols;       // Количество столбцов в матрице
} Matrix;

// Базовые операции
Matrix create_matrix(int rows, int cols);
void free_matrix(Matrix m);
Matrix matrix_add(Matrix a, Matrix b);
Matrix matrix_multiply(Matrix a, Matrix b);
Matrix matrix_transpose(Matrix m);

// Вспомогательные функции
void print_matrix(Matrix m);
Matrix matrix_from_array(double* data, int rows, int cols);
double matrix_sum(Matrix m);
#endif

