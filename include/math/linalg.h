#pragma once

/* NOTE: removing inline can be useful for debugging compiler behavior / benchmarking
   or just letting the compiler do its thang.
   */
#ifdef DO_NOT_DECLARE_INLINE
    #define STATIC_INLINE static
#else
    #define STATIC_INLINE static inline
#endif

#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>

template <size_t N>
    requires (N >= 1)
class Vector
{
    private:
        std::array<double, N> v{};

    public:
        Vector() = default;
        Vector(const std::array<double, N> values) : v(values) {}

        const static size_t dim = N;

        // mutable reference
        double& operator[](const size_t i) { return v[i]; }

        // copy
        double operator[](const size_t i) const { return v[i]; }

        Vector& operator=(const Vector& other) { v = other; }
        Vector operator=(const Vector other) const { v = other; }

        double x() const { return v[0]; }
        double y() const requires (N >= 2) { return v[1]; }
        double z() const requires (N >= 3) { return v[2]; }
        double w() const requires (N >= 4) { return v[3]; }

        double magnitude()
        {
            double mag{0.0};
            for (size_t i{0}; i < N; ++i)
            {
                mag += pow(v[i], 2.0);
            }
            return sqrt(mag);
        }

        double length()
        {
            return magnitude();
        }

        Vector normal()
        {
            Vector normalized{};
            for (size_t i{0}; i < N; ++i)
            {
                normalized[i] = v[i] / this->magnitude();
            }
            return normalized;
        }
};

using Vector2 = Vector<2>();
using Vector3 = Vector<3>();
using Vector4 = Vector<4>();

template <size_t N>
std::ostream& operator<<(std::ostream& stream, const Vector<N>& vec)
{
    // always show some fixed number of decimal points
    stream << std::fixed << std::setprecision(2);
    stream << "Vector<" << N << ">{ ";
    for (size_t i{0}; i < vec.size(); ++i)
    {
        double val = vec[i];
        if (i > 0)
        {
            stream << ", ";
        }
        stream << val;
    }
    stream << " }";
    return stream;
}

template <size_t N>
bool operator==(const Vector<N>& lhs, const Vector<N>& rhs)
{
    for (size_t i{0}; i < N; ++i)
    {
        if (lhs[i] != rhs[i])
        {
            return false;
        }
    }
    return true;
}

template <size_t N>
bool operator!=(const Vector<N>& lhs, const Vector<N>& rhs)
{
    return !(lhs == rhs);
}

template <size_t N>
Vector<N> operator+(const Vector<N>& lhs, const Vector<N>& rhs)
{
    Vector<N> v{};
    for (size_t i{0}; i < N; ++i)
    {
        v[i] = lhs[i] + rhs[i];
    }
    return v;
}

template <size_t N>
void operator+=(Vector<N>& lhs, const Vector<N>& rhs)
{
    for (size_t i{0}; i < N; ++i)
    {
        lhs[i] += rhs[i];
    }
}

template <size_t N>
Vector<N> operator-(const Vector<N>& lhs, const Vector<N>& rhs)
{
    return lhs + (rhs * -1);
}

template <size_t N>
void operator-=(Vector<N>& lhs, Vector<N>& rhs)
{
    for (size_t i{0}; i < N; ++i)
    {
        lhs[i] -= rhs[i];
    }
}

template <size_t N>
Vector<N> operator*(const Vector<N>& v, const double scalar)
{
    Vector<N> res{};
    for (size_t i{0}; i < N; ++i)
    {
        res[i] = v[i] * scalar;
    }
    return res;
}

template <size_t N>
Vector<N> operator*(const double scalar, const Vector<N>& v)
{
    return v * scalar;
}

template<size_t N>
Vector<N> operator*=(Vector<N>& v, const double scalar)
{
    for (size_t i{0}; i < N; ++i)
    {
        v[i] *= scalar;
    }
}

template<size_t N>
Vector<N> operator/(const Vector<N>& v, const double scalar)
{
    Vector<N> a{};
    for (size_t i{0}; i < N; ++i)
    {
        a[i] = v[i] / scalar;
    }
    return a;
}

template <typename VectorType>
double dot(const VectorType& lhs, const VectorType& rhs) {
    double v{0.0};
    for (size_t i{0}; i < VectorType::dim; ++i)
    {
        v += (lhs[i] * rhs[i]);
    }
    return v;
}

template <typename VectorType>
double distance(const VectorType& u, const VectorType& v) {
    double d{0.0};
    for (size_t i{0}; i < VectorType::dim; ++i)
    {
        d += pow((u[i] - v[i]), 2);
    }
    return sqrt(d);
}

STATIC_INLINE
double lerp(const double start, const double end, const double factor = 0.5) {
    return start + (end - start) * factor;
}

template <typename VectorType>
VectorType lerp(const VectorType& start, const VectorType& end, const double factor = 0.5) {
    VectorType v{};
    for (size_t i{0}; i < VectorType::dim; ++i)
    {
        v[i] = lerp(start[i], end[i], factor);
    }
    return v;
}

STATIC_INLINE Vector<3> cross(const Vector<3>& lhs, const Vector<3>& rhs)
{
    Vector<3> v{{
        lhs[1]*rhs[2] - lhs[2]*rhs[1],
        lhs[2]*rhs[0] - lhs[0]*rhs[2],
        lhs[0]*rhs[1] - lhs[1]*rhs[0]
    }};
    return v;
}

template <size_t Rows, size_t Cols>
    requires (Rows >= 1 && Cols >= 1)
class Matrix
{
    private:
        std::array<std::array<double, Cols>, Rows> m{};

    public:
        Matrix() = default;
        Matrix(const std::array<std::array<double, Cols>, Rows>& values) : m(values) {}

        const static size_t rows = Rows;
        const static size_t cols = Cols;

        // mutable reference
        auto& operator[](const size_t i) { return m[i]; }

        // const reference
        const auto& operator[](const size_t i) const { return m[i]; }
};

using Matrix3 = Matrix<3, 3>();
using Matrix4 = Matrix<4, 4>();

template <size_t N>
Matrix<N, N> identity()
{
    Matrix<N, N> mat{};
    for (size_t i{0}; i < N; ++i)
    {
        mat[i][i] = 1.0;
    }
    return mat;
}

template <size_t Rows, size_t Cols>
std::ostream& operator<<(std::ostream& stream, const Matrix<Rows, Cols>& matrix)
{
    stream << std::fixed << std::setprecision(2);
    stream << "Matrix<" << Rows << ", " << Cols << "> = \n";
    for (size_t row{0}; row < Rows; ++row)
    {
        // determine bracket types
        std::pair<std::string, std::string> brackets = {"⎢", "⎢"};
        if (row == 0)
        {
            brackets = {"⎡", "⎤"};
        }
        else if (row == Rows-1)
        {
            brackets = {"⎣", "⎦"};
        }
        // wrap around in brackets
        stream << brackets.first << " ";
        for (size_t col{0}; col < Cols; ++col)
        {
            // print the value
            stream << matrix[row][col] << " ";
        }
        stream << brackets.second << '\n';
    }
    return stream;
}

template<size_t Rows, size_t Cols>
bool operator==(const Matrix<Rows, Cols>& lhs, const Matrix<Rows, Cols>& rhs)
{
    for (size_t row{0}; row < Rows; ++row)
    {
        for (size_t col{0}; col < Cols; ++col)
        {
            if (lhs[row][col] != rhs[row][col])
            {
                return false;
            }
        }
    }
    return true;
}

template<size_t Rows, size_t Cols>
bool operator!=(const Matrix<Rows, Cols>& lhs, const Matrix<Rows, Cols>& rhs)
{
    return !(lhs == rhs);
}

template<size_t Rows, size_t Cols>
Matrix<Rows, Cols> operator+(const Matrix<Rows, Cols>& lhs, const Matrix<Rows, Cols>& rhs)
{
    Matrix<Rows, Cols> m{};
    for (size_t row{0}; row < Rows; ++row)
    {
        for (size_t col{0}; col < Cols; ++col)
        {
            m[row][col] = lhs[row][col] + rhs[row][col];
        }
    }
    return m;
}

template<size_t Rows, size_t Cols>
void operator+=(Matrix<Rows, Cols>& lhs, const Matrix<Rows, Cols>& rhs)
{
    for (size_t row{0}; row < Rows; ++row)
    {
        for (size_t col{0}; col < Cols; ++col)
        {
            lhs[row][col] += rhs[row][col];
        }
    }
}

template<size_t Rows, size_t Cols>
Matrix<Rows, Cols> operator-(const Matrix<Rows, Cols>& lhs, const Matrix<Rows, Cols>& rhs)
{
    Matrix<Rows, Cols> m{};
    for (size_t row{0}; row < Rows; ++row)
    {
        for (size_t col{0}; col < Cols; ++col)
        {
            m[row][col] = lhs[row][col] - rhs[row][col];
        }
    }
    return m;
}

template<size_t Rows, size_t Cols>
void operator-=(Matrix<Rows, Cols>& lhs, const Matrix<Rows, Cols>& rhs)
{
    for (size_t row{0}; row < Rows; ++row)
    {
        for (size_t col{0}; col < Cols; ++col)
        {
            lhs[row][col] -= rhs[row][col];
        }
    }
}

template<size_t Rows, size_t Cols>
Matrix<Rows, Cols> operator*(const Matrix<Rows, Cols>& mat, const double scalar)
{
    Matrix<Rows, Cols> m{};
    for (size_t row{0}; row < Rows; ++row)
    {
        for (size_t col{0}; col < Cols; ++col)
        {
            m[row][col] = mat[row][col] * scalar;
        }
    }
    return m;
}

template<size_t Rows, size_t Cols>
Matrix<Rows, Cols> operator*(const double scalar, const Matrix<Rows, Cols>& mat)
{
    return mat * scalar;
}

template<size_t Rows, size_t Cols>
void operator*=(Matrix<Rows, Cols>& mat, const double scalar)
{
    for (size_t row{0}; row < Rows; ++row)
    {
        for (size_t col{0}; col < Cols; ++col)
        {
            mat[row][col] *= scalar;
        }
    }
}

template<size_t Rows, size_t Cols>
Matrix<Rows, Cols> operator/(const Matrix<Rows, Cols>& mat, const double scalar)
{
    Matrix<Rows, Cols> m{};
    for (size_t row{0}; row < Rows; ++row)
    {
        for (size_t col{0}; col < Cols; ++col)
        {
            m[row][col] = mat[row][col] / scalar;
        }
    }
    return m;
}

template<size_t Rows, size_t Cols>
void operator/=(Matrix<Rows, Cols>& mat, const double scalar)
{
    for (size_t row{0}; row < Rows; ++row)
    {
        for (size_t col{0}; col < Cols; ++col)
        {
            mat[row][col] /= scalar;
        }
    }
}

template<size_t Rows, size_t Inner, size_t Cols>
Matrix<Rows, Cols> operator*(const Matrix<Rows, Inner>& lhs, const Matrix<Inner, Cols>& rhs)
{
    /*
       Implementing this was trickier than I thought.
       It's helpful to think of indices `i` and `j` as the current 'destination' cells.
       `k` is used to match the correct pair of elements.
    */

    Matrix<Rows, Cols> m{};
    // First two loops for getting the destination of `result`
    for (size_t row{0}; row < Rows; ++row)
    {
        for (size_t col{0}; col < Cols; ++col)
        {
            // Third loop for calculating m[row][col]
            double sum{0.0};
            for (size_t inner{0}; inner < Inner; ++inner)
            {
                sum += lhs[row][inner] * rhs[inner][col];
            }
            m[row][col] = sum;
        }
    }
    return m;
}

// NOTE: matrix-vector and vector-matrix multiplication operations will return a vector.
// The matrix *transforms* the dimensional representation of a vector, thus the end result is always going to be a vector.

template<size_t Rows, size_t Cols>
Vector<Rows> operator*(const Matrix<Rows, Cols>& M, const Vector<Cols>& V)
{
    // matrix-vector multiplication
    // (rows x cols) * (cols x 1) = (rows x 1)

    Vector<Rows> v{};
    for (size_t row{0}; row < Rows; ++row)
    {
        for (size_t col{0}; col < Cols; ++col)
        {
            v[row] += M[row][col] * V[col];
        }
    }
    return v;
}

template<size_t Rows, size_t Cols>
Vector<Cols> operator*(const Vector<Rows>& V, const Matrix<Rows, Cols>& M)
{
    // vector-matrix multiplication
    // (1 x rows) * (rows x cols) = (1 x cols)

    Vector<Cols> v{};
    for (size_t col{0}; col < Cols; ++col)
    {
        for (size_t row{0}; row < Rows; ++row)
        {
            v[col] += V[row] * M[row][col];
        }
    }
    return v;
}

// TODO: matrix inverse (also needs test)
