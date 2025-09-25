#include "matrix.h"
#include <iostream>

int main() {
    try {
        // Демонстрация работы библиотеки матриц
        std::cout << "=== Matrix Calculator Demo ===" << std::endl;

        // Создание матриц
        Matrix A = create_matrix(2, 2);
        Matrix B = create_matrix(2, 2);

        // Заполнение матриц тестовыми данными
        A.data[0][0] = 1.0; A.data[0][1] = 2.0;
        A.data[1][0] = 3.0; A.data[1][1] = 4.0;

        B.data[0][0] = 5.0; B.data[0][1] = 6.0;
        B.data[1][0] = 7.0; B.data[1][1] = 8.0;

        std::cout << "Matrix A:" << std::endl;
        print_matrix(A);

        std::cout << "Matrix B:" << std::endl;
        print_matrix(B);

        // Сложение матриц
        Matrix sum = matrix_add(A, B);
        std::cout << "A + B:" << std::endl;
        print_matrix(sum);

        // Умножение матриц
        Matrix product = matrix_multiply(A, B);
        std::cout << "A * B:" << std::endl;
        print_matrix(product);

        // Транспонирование
        Matrix transposed = matrix_transpose(A);
        std::cout << "Transpose of A:" << std::endl;
        print_matrix(transposed);

        // Освобождение памяти
        free_matrix(A);
        free_matrix(B);
        free_matrix(sum);
        free_matrix(product);
        free_matrix(transposed);

        std::cout << "Demo completed successfully!" << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}