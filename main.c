#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Struct Vector
typedef struct Vector{
    float* pointer;
    int size;
} Vector;

// Struct Matrix
typedef struct Matrix{
    float** pointer;
    int row;
    int col;
} Matrix;

float* mallocing(int size);
void print_vectors (Vector vector);
Vector sum (Vector vector_1, Vector vector_2);
Vector scalar(Vector vector, float scalar);
Vector subtraction(Vector vector_1, Vector vector_2);
float vector_length(Vector vector_);
float dot_product(Vector vector_1, Vector vector_2);
float cosine_similarity(Vector vector_1, Vector vector_2);
Vector matrix_vector(Vector vector, Matrix matrixM);
Matrix matrix_creator(int matrix_row, int matrix_col, int constant);
void print_matrices (Matrix matrix);
Matrix matrix_multiplication(Matrix matrix_1, Matrix matrix_2);
void free_matrix(Matrix matrixM);

int main(void) {

    // Vector struct creation
    Vector vector_1 = {mallocing(2), 2};
    Vector vector_2 = {mallocing(2), 2};

    if (vector_1.pointer == NULL) {
        printf("Vector_1 memory allocation was unsuccessful\n");
        return 1;
    }
    if (vector_2.pointer == NULL) {
        printf("Vector_2 memory allocation was unsuccessfulc");
        return 1;
    }
    if (vector_1.size != vector_2.size) {
        printf("Addition of different rank vectors are impossible\n");
        return 1;
    }
    
    // Scalars for the vectors
    float scalar_1 = 3;
    float scalar_2 = -1;

    // Matrix values
    int matrix_col_1 = 2;
    int matrix_row_1 = 2;
    int matrix_col_2 = 3;
    int matrix_row_2 = 2;
    int constant_1 = 1;
    int constant_2 = -2;
    
    // Create matrices
    Matrix matrix_1 = matrix_creator(matrix_row_1, matrix_col_1, constant_1);
    Matrix matrix_2 = matrix_creator(matrix_row_2, matrix_col_2, constant_2);

    // Giving vectors their values
    for(int i = 0; i < vector_1.size; i++) {
        vector_1.pointer[i] = (i+1)*1.5;
    }
    for (int i = vector_2.size; i > 0; i--) {
        vector_2.pointer[vector_1.size-i] = i * 2;
    }

    // Executing the functions
    Vector sum_final = sum(vector_1, vector_2);
    Vector product_1 = scalar(vector_1, scalar_1);
    Vector product_2 = scalar(vector_2, scalar_2);
    Vector difference = subtraction(vector_1, vector_2);
    float length_1 = vector_length(vector_1);
    float length_2 = vector_length(vector_2);
    float dot = dot_product(vector_1, vector_2);
    float cosine = cosine_similarity(vector_1, vector_2);
    Vector matrixxedd_vector = matrix_vector(vector_1, matrix_1);
    Matrix matrix_product = matrix_multiplication(matrix_1, matrix_2);
    
    // Printing the results
    printf("Vector 1: ");
    print_vectors(vector_1);
    printf("Vector 2: ");
    print_vectors(vector_2);
    printf("Sum: ");
    print_vectors(sum_final);
    printf("Scalar product 1: ");
    print_vectors(product_1);
    printf("Scalar product 2: ");
    print_vectors(product_2);
    printf("Difference: ");
    print_vectors(difference);
    printf("Vector length 1: %f\n", length_1);
    printf("Vector length 2: %f\n", length_2);
    printf("Dot product: %f\n", dot);
    printf("Cosine similarity: %f\n", cosine);
    printf("Vector and matrix product: ");
    print_vectors(matrixxedd_vector);
    printf("Matrix 1: \n");
    print_matrices(matrix_1);
    printf("Matrix 2: \n");
    print_matrices(matrix_2);
    printf("Matrix multiplication: ");
    print_matrices(matrix_product);

    // Free the memory
    free(sum_final.pointer);
    free(vector_1.pointer);
    free(vector_2.pointer);
    free(product_1.pointer);
    free(product_2.pointer);
    free(difference.pointer);
    free(matrixxedd_vector.pointer);
    free_matrix(matrix_1);
    free_matrix(matrix_2);
    free_matrix(matrix_product);
    return 0;
}


// Allocating memory for the vectors
float* mallocing(int size) 
{
    float *array = (float*)malloc(sizeof(float) * size);
    if (array == NULL) {
        printf("Sajnos nem sikerült a memória allokációja\n");
        return NULL;
    }
    return array;
}

// Summing two vectors
Vector sum (Vector vector_1, Vector vector_2) {
    Vector sum_1 = {mallocing(vector_1.size * sizeof(float)), vector_1.size};
    for (int i = 0; i < sum_1.size; i++) {
        sum_1.pointer[i] = vector_1.pointer[i] + vector_2.pointer[i];
    }
    return sum_1;
}

// Print the result
void print_vectors (Vector vector) {
    printf("[");
    for (int i = 0; i < vector.size; i++) {
        printf("%f", vector.pointer[i]);
        if (i != vector.size - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

// Print matrices
void print_matrices (Matrix matrix) {
    for (int i = 0; i < matrix.row; i++) {
        printf("[");
        for (int j = 0; j < matrix.col; j++) {
            printf("%f", matrix.pointer[i][j]);
            if (j != (matrix.col - 1)) {
                printf(", ");
            }
        }
        printf("]");
    }
    printf("\n");
}

// Scalar product
Vector scalar(Vector vector_, float scalar) {
    Vector product = {mallocing(vector_.size * sizeof(float)), vector_.size};
    for (int i = 0; i < product.size; i++) {
        product.pointer[i] = vector_.pointer[i] * scalar;
    }
    return product;
}

// Subtraction
Vector subtraction(Vector vector_1, Vector vector_2) {
    Vector subtract = {mallocing(vector_1.size * sizeof(float)), vector_1.size};
    for (int i = 0; i < subtract.size; i++) {
        subtract.pointer[i] = vector_1.pointer[i] - vector_2.pointer[i];
    }
    return subtract;
}

// Vector length
float vector_length(Vector vectorV) {
    float sum = 0;
    for (int i = 0; i < vectorV.size; i++) {
        sum += vectorV.pointer[i] * vectorV.pointer[i];
    }
    float length = sqrt(sum);
    return length;
}

// Dot product
float dot_product(Vector vector_1, Vector vector_2) {
    float dot = 0;
    for (int i = 0; i < vector_1.size; i++) {
        dot += (vector_1.pointer[i] * vector_2.pointer[i]);
    }
    return dot;
}

// Cosine similarity
float cosine_similarity(Vector vector_1, Vector vector_2) {
    float dot = dot_product(vector_1, vector_2);
    float length_1 = vector_length(vector_1);
    float length_2 = vector_length(vector_2);
    float cosine = (dot / (length_1 * length_2));
    return cosine;
}

// Matrix and vector product
Vector matrix_vector(Vector vector, Matrix matrixM) {
    if (matrixM.row != vector.size) {
        printf("Sajnos különböző dimenziókat nem lehet összeszorozni és te mégis megpróbáltad.\n");
        Vector vectorN = {NULL, 0};
        return vectorN;
    }
    Vector transformed = {mallocing(vector.size * sizeof(float)), vector.size};
    for (int i = 0; i < vector.size; i++) {
        transformed.pointer[i] = 0;
    }
    for (int i = 0; i < vector.size; i++) {
        for (int j = 0; j < matrixM.col; j++) {
            transformed.pointer[i] += matrixM.pointer[i][j] * vector.pointer[j];
        }
    }
    return transformed;
}

// Matrix multiplication
Matrix matrix_multiplication(Matrix matrix_1, Matrix matrix_2) {
    if (matrix_1.col != matrix_2.row) {
        printf("Sajnos nem szorozhatsz ossze ilyen matrixszokat");
        Matrix matrix_null = {NULL, 0, 0};
        return matrix_null;
        }
    Matrix product = matrix_creator(matrix_1.row, matrix_2.col, 0);
    for (int i = 0; i < matrix_1.row; i++) {
        for (int j = 0; j < matrix_2.col; j++) {
            product.pointer[i][j] = 0;
        }
    }
    // Multiply the matrices
    for (int i = 0; i < matrix_1.row; i++){
        for (int j = 0; j < matrix_2.col; j++) {
            for (int k = 0; k < matrix_1.col; k++) {
                product.pointer[i][j] += matrix_1.pointer[i][k] * matrix_2.pointer[k][j];
            }
        }
    }
    return product;
}

// Matrix initialization
Matrix matrix_creator(int matrix_row, int matrix_col, int constant) {
    Matrix matrixM = {(float**)malloc(matrix_row * sizeof(float*)), matrix_row, matrix_col};
    for (int i = 0; i < matrix_row; i++) {
        Vector row_matrix = {mallocing(matrix_col * sizeof(float)), matrix_col};
        for (int j = 0; j < matrix_col; j++) {
            row_matrix.pointer[j] = j + constant;
        }
        matrixM.pointer[i] = row_matrix.pointer;
    }
    return matrixM;
}

// Free the matrices
void free_matrix(Matrix matrixM) {
    for (int i = 0; i < matrixM.row; i++) {
        free(matrixM.pointer[i]);
    }
    free(matrixM.pointer);
}


//Vektor műveletek:
//1. összeadás
//2. skalárral való szorzás
//3. kivonás
//4. vektor hossza
//5. dot product
//6. cosine similarity
//7. mátrixszal való szorzás Ax=b
//8. 2 mátrixszal való szorzás ABx=c
//9. a vektor hossza egy külön változóban van most tárolva... mire jó a struct?