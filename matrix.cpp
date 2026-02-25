/**
 * @file matrix.cpp
 * @brief Implementation of the matrix class and operators.
 * @version 0.1
 * @date 2024-10-08
 * 
 * @copyright Copyright (c) 2024
 * 
 */
#include "matrix.h"
#include <stdexcept>
#include <iomanip>

// Constructor
Matrix::Matrix(unsigned int rows, unsigned int cols) : m(rows), n(cols) {
    ar = new double*[m];
    for (unsigned int i = 0; i < m; ++i) {
        ar[i] = new double[n];
        for(unsigned int j=0; j<n; j++) {
            ar[i][j] = 0;
        }
    }
}

// Copy constructor
Matrix::Matrix(const Matrix& rhs) : Matrix(rhs.m, rhs.n) { 
    for(int i=0; i<m; i++) {
        for(int j=0; j<n; j++) {
            ar[i][j] = rhs.ar[i][j];
        }
    }
}

// Destructor
Matrix::~Matrix() {
    for (unsigned int i = 0; i < m; ++i) {
        delete[] ar[i];
    }
    delete[] ar;
}

// Get number of rows
int Matrix::getRows() const {
    return m;
}

// Get number of columns
int Matrix::getCols() const {
    return n;
}

// Access element
double& Matrix::at(unsigned int row, unsigned int col) {
    if (row >= m || col >= n) {
        throw std::out_of_range("Matrix indices out of range");
    }
    return ar[row][col];
}


// Access element
const double& Matrix::at(unsigned int row, unsigned int col) const {
    if (row >= m || col >= n) {
        throw std::out_of_range("Matrix indices out of range");
    }
    return ar[row][col];
}

// Assignment operator
Matrix& Matrix::operator=(const Matrix& rhs) {
    if (this == &rhs) {
        return *this;
    }
    if (m != rhs.m || n != rhs.n) {
        for (unsigned int i = 0; i < m; ++i) {
            delete[] ar[i];
        }
        delete[] ar;
        m = rhs.m;
        n = rhs.n;
        ar = new double*[m];
        for (unsigned int i = 0; i < m; ++i) {
            ar[i] = new double[n];
        }
    }
    for (unsigned int i = 0; i < m; ++i) {
        for (unsigned int j = 0; j < n; ++j) {
            ar[i][j] = rhs.ar[i][j];
        }
    }
    return *this;
}


// Addition operator
Matrix operator+(const Matrix& m1, const Matrix& m2) {
    if (m1.getRows() != m2.getRows() || m1.getCols() != m2.getCols()) {
        throw std::invalid_argument("Matrices must have the same dimensions for addition");
    }
    Matrix result(m1.getRows(), m1.getCols());
    for (unsigned int i = 0; i < m1.getRows(); ++i) {
        for (unsigned int j = 0; j < m1.getCols(); ++j) {
            result.at(i, j) = m1.at(i,j) + m2.at(i,j);
        }
    }
    return result;
}

// Subtraction operator
Matrix operator-(const Matrix& m1, const Matrix& m2) {
    if (m1.getRows() != m2.getRows() || m1.getCols() != m2.getCols()) {
        throw std::invalid_argument("Matrices must have the same dimensions for subtraction");
    }
    Matrix result(m1.getRows(), m1.getCols());
    for (unsigned int i = 0; i < m1.getRows(); ++i) {
        for (unsigned int j = 0; j < m1.getCols(); ++j) {
            result.at(i, j) = m1.at(i,j) - m2.at(i,j);
        }
    }
    return result;
}

// Multiplication operator
Matrix operator*(const Matrix& m1, const Matrix& m2) {
    if (m1.getCols() != m2.getRows()) {
        throw std::invalid_argument("Matrices must have compatible dimensions for multiplication");
    }
    Matrix result(m1.getRows(), m2.getCols());
    for (unsigned int i = 0; i < m1.getRows(); ++i) {
        for (unsigned int j = 0; j < m2.getCols(); ++j) {
            for (unsigned int k = 0; k < m1.getCols(); ++k) {
                result.at(i, j) += m1.at(i,k) * m2.at(k,j);
            }
        }
    }
    return result;
}

// Scalar multiplication operator (scalar * matrix)
Matrix operator*(double scalar, const Matrix& m) {
    Matrix result(m.getRows(), m.getCols());
    for (unsigned int i = 0; i < m.getRows(); ++i) {
        for (unsigned int j = 0; j < m.getCols(); ++j) {
            result.at(i, j) = scalar * m.at(i, j);
        }
    }
    return result;
}

// Scalar multiplication operator (matrix * scalar)
Matrix operator*(const Matrix& m, double scalar) {
    return scalar * m;
}

// Output operator
std::ostream& operator<<(std::ostream& os, const Matrix& m) {
    for (unsigned int i = 0; i < m.getRows(); ++i) {
        for (unsigned int j = 0; j < m.getCols(); ++j) {
            os << std::setw(10) << m.at(i,j) << " ";
        }
        os << std::endl;
    }
    return os;
}

// Input operator
std::istream& operator>>(std::istream& is, Matrix& m) {
    for (unsigned int i = 0; i < m.getRows(); ++i) {
        for (unsigned int j = 0; j < m.getCols(); ++j) {
            is >> m.at(i, j);
        }
    }
    return is;
}