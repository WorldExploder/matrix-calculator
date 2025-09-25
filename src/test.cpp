#include "matrix.h"
#include <iostream>
#include <cassert>

void test_create_and_free() {
    std::cout << "Testing create_matrix and free_matrix..." << std::endl;
    
    Matrix m = create_matrix(3, 3);
    assert(m.rows == 3);
    assert(m.cols == 3);
    assert(m.data != nullptr);
    
    // Проверка инициализации нулями
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            assert(m.data[i][j] == 0.0);
        }
    }
    
    free_matrix(m);
    std::cout << "✓ create_and_free test passed" << std::endl;
}

void test_matrix_sum() {
    std::cout << "Testing matrix sum..." << std::endl;
    
    double data[] = {1, 2, 3, 4, 5, 6};
    Matrix m = matrix_from_array(data, 2, 3);
    
    double sum = matrix_sum(m);
    assert(sum == 21);  // 1+2+3+4+5+6 = 21
    
    free_matrix(m);
    std::cout << "✓ matrix_sum test passed" << std::endl;
}

void test_matrix_addition() {
    std::cout << "Testing matrix addition..." << std::endl;
    
    double dataA[] = {1, 2, 3, 4};
    double dataB[] = {5, 6, 7, 8};
    
    Matrix A = matrix_from_array(dataA, 2, 2);
    Matrix B = matrix_from_array(dataB, 2, 2);
    
    Matrix result = matrix_add(A, B);
    
    assert(result.data[0][0] == 6);
    assert(result.data[0][1] == 8);
    assert(result.data[1][0] == 10);
    assert(result.data[1][1] == 12);
    
    free_matrix(A);
    free_matrix(B);
    free_matrix(result);
    std::cout << "✓ matrix_addition test passed" << std::endl;
}

void test_matrix_multiplication() {
    std::cout << "Testing matrix multiplication..." << std::endl;
    
    double dataA[] = {1, 2, 3, 4};
    double dataB[] = {5, 6, 7, 8};
    
    Matrix A = matrix_from_array(dataA, 2, 2);
    Matrix B = matrix_from_array(dataB, 2, 2);
    
    Matrix result = matrix_multiply(A, B);
    
    assert(result.data[0][0] == 19);  // 1*5 + 2*7
    assert(result.data[0][1] == 22);  // 1*6 + 2*8
    assert(result.data[1][0] == 43);  // 3*5 + 4*7
    assert(result.data[1][1] == 50);  // 3*6 + 4*8
    
    free_matrix(A);
    free_matrix(B);
    free_matrix(result);
    std::cout << "✓ matrix_multiplication test passed" << std::endl;
}

void test_matrix_transpose() {
    std::cout << "Testing matrix transpose..." << std::endl;
    
    double data[] = {1, 2, 3, 4, 5, 6};
    Matrix original = matrix_from_array(data, 2, 3);
    Matrix transposed = matrix_transpose(original);
    
    assert(transposed.rows == 3);
    assert(transposed.cols == 2);
    assert(transposed.data[0][0] == 1);
    assert(transposed.data[0][1] == 4);
    assert(transposed.data[1][0] == 2);
    assert(transposed.data[1][1] == 5);
    assert(transposed.data[2][0] == 3);
    assert(transposed.data[2][1] == 6);
    
    free_matrix(original);
    free_matrix(transposed);
    std::cout << "✓ matrix_transpose test passed" << std::endl;
}

void test_invalid_operations() {
    std::cout << "Testing invalid operations..." << std::endl;
    
    // Тест создания матрицы с неверными размерами
    try {
        Matrix m = create_matrix(-1, 5);
        assert(false); // Не должно сюда попасть
    } catch (const std::exception& e) {
        std::cout << "✓ Invalid size exception caught: " << e.what() << std::endl;
    }
    
    // Тест сложения несовместимых матриц
    Matrix A = create_matrix(2, 2);
    Matrix B = create_matrix(3, 3);
    
    try {
        Matrix result = matrix_add(A, B);
        assert(false); // Не должно сюда попасть
    } catch (const std::exception& e) {
        std::cout << "✓ Invalid addition exception caught: " << e.what() << std::endl;
    }
    
    free_matrix(A);
    free_matrix(B);
}

int main() {
    std::cout << "=== Starting Matrix Library Tests ===" << std::endl;
    
    test_create_and_free();
    test_matrix_addition();
    test_matrix_multiplication();
    test_matrix_transpose();
    test_invalid_operations();
    
    std::cout << "=== All tests passed! ===" << std::endl;
    return 0;
}