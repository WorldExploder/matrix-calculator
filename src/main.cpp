#include "matrix.h"
#include <iostream>

int main() {
    try {
        // Создание матриц
        Matrix A = create_matrix(2, 2);
        Matrix B = create_matrix(2, 2);

        // Заполнение данными
        A.data[0][0] = 1; A.data[0][1] = 2;
        A.data[1][0] = 3; A.data[1][1] = 4;

        B.data[0][0] = 5; B.data[0][1] = 6;
        B.data[1][0] = 7; B.data[1][1] = 8;

        // Вывод матриц
        std::cout << "Matrix A:" << std::endl;
        print_matrix(A);

        std::cout << "Matrix B:" << std::endl;
        print_matrix(B);

        // Освобождение памяти
        free_matrix(A);
        free_matrix(B);

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}