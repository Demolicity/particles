//
// Created by Jack Collins on 12/4/25.
//
#include "Matrices.h"
using namespace Matrices;
///Add each corresponding element.
///usage: c = a + b;
Matrix Matrices::operator+(const Matrix& a, const Matrix& b)
{

    Matrices::Matrix r(a.getRows(), a.getCols());
    for (int i = 0; i < a.getRows(); ++i) {
        for (int j = 0; j < b.getCols(); ++j) {
            r(i,j) = a(i,j) + b(i,j);
        }
    }
    return r;
}
///Matrix multiply.
///usage: c = a * b;
Matrix Matrices::operator*(const Matrix &a, const Matrix &b)
{
    if (a.getCols() != b.getRows()) {
        throw std::invalid_argument("Matrix Matrices::operator*(const Matrix &a, const Matrix &b");
    }
    int m = a.getRows();
    int n = a.getCols();
    int p = b.getCols();
    Matrix r(m,p);


        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < p; ++j) {
                double sum = 0.0;
                for (int k = 0; k < n; ++k) {
                    sum += a(i,k) * b(k,j);

                }
                r(i,j) = sum;
            }
        }
    return r;
}
///Matrix comparison.
///usage: a == b
bool operator==(const Matrix& a, const Matrix& b)
{
    int A_ROWS, A_COLS, B_ROWS, B_COLS;
    A_ROWS = a.getRows(); A_COLS = a.getCols();
    B_ROWS = b.getRows(); B_COLS = b.getCols();
    //Quick return if Matrices are different sizes.
    if (A_ROWS != B_ROWS || A_COLS != B_COLS) {
        return false;
    }
    // Loop through and check each element
    for (int i = 0; i < A_ROWS; ++i) {
        for (int j = 0; j < A_COLS; ++j) {
            if (a(i, j) != b(i, j)) {
                return false;
            }
        }
    }
    //Return true if all elements are equal
    return true;
}
///Matrix comparison.
///usage: a != b
bool operator!=(const Matrix& a, const Matrix& b)
{
    int A_ROWS, A_COLS, B_ROWS, B_COLS;
    A_ROWS = a.getRows(); A_COLS = a.getCols();
    B_ROWS = b.getRows(); B_COLS = b.getCols();
    //Quick return if Matrices are different sizes.
    if (A_ROWS != B_ROWS || A_COLS != B_COLS) {
        return true;
    }
    // Loop through and check each element
    for (int i = 0; i < A_ROWS; ++i) {
        for (int j = 0; j < A_COLS; ++j) {
            if (a(i, j) != b(i, j)) {
                return true;
            }
        }
    }
    //Return true if all elements are equal
    return false;
}
///Output matrix.
///Separate columns by ' ' and rows by '\n'
ostream& operator<<(ostream& os, const Matrix& a)
{
    int A_ROWS = a.getRows(); int A_COLS = a.getCols();
    for (int i = 0; i < A_ROWS; ++i) {
        for (int j = 0; j < A_COLS; ++j) {
           os << a(i,j) << " ";
        }
        os << "\n";
    }
    return os;
}

Matrix::Matrix(int _rows, int _cols) : rows(_rows), cols(_cols)
{

    a.resize(rows);
    fill(a.begin(), a.end(), vector<double>(cols,0));
}
///Call the parent constructor to create a 2x2 matrix
///Then assign each element as follows:
/*
cos(theta) -sin(theta)
sin(theta) cos(theta)
*/
///theta represents the angle of rotation in radians, counter-clockwise
RotationMatrix::RotationMatrix(double theta) : Matrix(2,2)
{
    int i = 0; int j = 0;
     a.at(i) = {
         cos(theta), -sin(theta)
    };
    a.at(1) = {
        sin(theta), cos(theta)
    };
   // a.at(0, 0) = cos(theta);


}

///Call the parent constructor to create a 2x2 matrix
///Then assign each element as follows:
/*
scale 0
0 scale
*/
///scale represents the size multiplier
ScalingMatrix::ScalingMatrix(double scale) : Matrix(2,2)
{
    a = {
        {scale, 0},
        {0, scale}
    };
}

///Call the parent constructor to create a 2xn matrix
///Then assign each element as follows:
/*
xShift xShift xShift ...
yShift yShift yShift ...
*/
///paramaters are xShift, yShift, and nCols
///nCols represents the number of columns in the matrix
///where each column contains one (x,y) coordinate pair
TranslationMatrix::TranslationMatrix(double xShift, double yShift, int nCols) : Matrix(2, nCols)
{
    try {
        for (int i = 0; i < (this->getRows()); ++i) {
            for (int j = 0; j < (this->getCols()); ++j) {
                if (i % 2 == 0) {
                    (*this)(i,j) = {xShift};
                } else {
                    (*this)(i,j) = yShift;
                }
            }
        }

    } catch (std::out_of_range&e) {
        cout << "Caught out of range error from TranslationMatrix constructor: " << e.what() << "\n";

    }

}