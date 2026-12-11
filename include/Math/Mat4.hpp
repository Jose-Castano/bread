#pragma once
#include "Math/Vec4.hpp"
#include "Math/Vec3.hpp"
#include "Math/Funcs.hpp"


// Mat4 is in row major
template<typename T>
requires(Core::IsArithmetic<T>)
struct [[nodiscard]] Mat4T
{
    using Type = T;
    using Vector3Type = Vector3T<Type>;
    using VectorType = Vector4T<Type>;

    VectorType matrix[4];

    static constexpr Mat4T identity()
    {
        return Mat4T
        {
            VectorType(1, 0, 0, 0),
            VectorType(0, 1, 0, 0),
            VectorType(0, 0, 1, 0),
            VectorType(0, 0, 0, 1)
        };
    }

    static constexpr Mat4T view(const Vector3Type& eye, const Vector3Type& target, const Vector3Type& up)
    {
        Vector3Type z = target - eye;
        z.normalize();
        Vector3Type x = Vector3Type::cross(up, z);
        x.normalize();
        Vector3Type y = Vector3Type::cross(z, x);
        y.normalize();

        return Mat4T
        {
            VectorType(x.x, x.y, x.z, -x.dot(eye)),
            VectorType(y.x, y.y, y.z, -y.dot(eye)),
            VectorType(z.x, z.y, z.z, -z.dot(eye)),
            VectorType(0, 0, 0, 1)
        };
    }

    static constexpr Mat4T translation(const Vector3& t)
    {
        return Mat4T
        {
            VectorType(1, 0, 0, t.x),
            VectorType(0, 1, 0, t.y),
            VectorType(0, 0, 1, t.z),
            VectorType(0, 0, 0, 1)
        };
    }

    static constexpr Mat4T scaling(const Vector3& s)
    {
        return Mat4T
        {
            VectorType(s.x, 0, 0, 0),
            VectorType(0, s.y, 0, 0),
            VectorType(0, 0, s.z, 0),
            VectorType(0, 0, 0, 1)
        };
    }

    static constexpr Mat4T rotation_z(const Type radians)
    {
        const Type c = Math::cos(radians);
        const Type s = Math::sin(radians);

        return Mat4T
        {
            VectorType(c, -s, 0, 0),
            VectorType(s, c, 0, 0),
            VectorType(0, 0, 1, 0),
            VectorType(0, 0, 0, 1)
        };
    }

    static constexpr Mat4T rotation_y(const Type radians)
    {
        const Type c = Math::cos(radians);
        const Type s = Math::sin(radians);

        return Mat4T
        {
            VectorType(c, 0, s, 0),
            VectorType(0, 1, 0, 0),
            VectorType(-s, 0, c, 0),
            VectorType(0, 0, 0, 1)
        };
    }

    static constexpr Mat4T rotation_x(const Type radians)
    {
        const Type c = Math::cos(radians);
        const Type s = Math::sin(radians);

        return Mat4T
        {
            VectorType(1, 0, 0, 0),
            VectorType(0, c, -s, 0),
            VectorType(0, s, c, 0),
            VectorType(0, 0, 0, 1)
        };
    }

    constexpr Mat4T()
    {
        *this = identity();
    }

    constexpr Mat4T(const VectorType& _00, const VectorType& _10, const VectorType& _20, const VectorType& _30)
    {
        matrix[0] = _00;
        matrix[1] = _10;
        matrix[2] = _20;
        matrix[3] = _30;
    }

    constexpr VectorType& operator[](usize index)
    {
        DebugAssert(index < 4, "index can only be 0, 1, 2 or 3");
        return matrix[index];
    }

    constexpr const VectorType& operator[](usize index) const
    {
        DebugAssert(index < 4, "index can only be 0, 1, 2 or 3");
        return matrix[index];
    }

    constexpr Mat4T operator*(const Mat4T& mat) const
    {
        Mat4T output = identity();

        for (usize i = 0; i < 4; ++i)
        {
            for (usize j = 0; j < 4; ++j)
            {
                output[i][j] =
                    matrix[i][0] * mat[0][j] +
                    matrix[i][1] * mat[1][j] +
                    matrix[i][2] * mat[2][j] +
                    matrix[i][3] * mat[3][j];
            }
        }

        return output;
    }

    constexpr VectorType operator*(const VectorType& column) const
    {
        VectorType result{};

        for (i32 i = 0; i < 4; ++i)
        {
            result[i] = matrix[i].dot(column);
        }

        return result;
    }

    constexpr Mat4T& operator*=(const Mat4T& mat)
    {
        *this = (*this) * mat;
        return *this;
    }

    constexpr Mat4T transposing()
    {
        Mat4T transposed = {};

        for (i32 i = 0; i < 4; ++i)
        {
            for (i32 j = 0; j < 4; ++j)
            {
                transposed[j][i] = matrix[i][j];  // Swap row and column
            }
        }

        return transposed;
    }

    constexpr void transpose()
    {
        Mat4T transposed{};

        for (i32 i = 0; i < 4; ++i)
        {
            for (i32 j = 0; j < 4; ++j)
            {
                transposed[j][i] = matrix[i][j];  // Swap row and column
            }
        }

        Core::Mem::Placement(*this, transposed);
    }

    constexpr void look_at(const Vector3Type& eye, const Vector3Type& target, const Vector3Type& up)
    {
        Vector3Type z = target - eye;
        z.normalize();
        Vector3Type x = Vector3Type::cross(up, z);
        x.normalize();
        Vector3Type y = Vector3Type::cross(z, x);
        y.normalize();

        matrix[0] = VectorType(x.x, x.y, x.z, -x.dot(eye));
        matrix[1] = VectorType(y.x, y.y, y.z, -y.dot(eye));
        matrix[2] = VectorType(z.x, z.y, z.z, -z.dot(eye));
        matrix[3] = VectorType(0, 0, 0, 1);
    }

    constexpr void translate(const Vector3Type& t)
    {
        matrix[0][3] += t.x;
        matrix[1][3] += t.y;
        matrix[2][3] += t.z;
    }

    constexpr void scale(const Vector3Type& s)
    {
        matrix[0] *= s.x;
        matrix[1] *= s.y;
        matrix[2] *= s.z;
    }

    constexpr Mat4T inverse()
    {
        Mat4T m = *this;
        Mat4T out = {};
        Type cof00 = m[1][1] * (m[2][2] * m[3][3] - m[2][3] * m[3][2]) -
                  m[1][2] * (m[2][1] * m[3][3] - m[2][3] * m[3][1]) +
                  m[1][3] * (m[2][1] * m[3][2] - m[2][2] * m[3][1]);

        Type cof01 = -(m[1][0] * (m[2][2] * m[3][3] - m[2][3] * m[3][2]) -
                        m[1][2] * (m[2][0] * m[3][3] - m[2][3] * m[3][0]) +
                        m[1][3] * (m[2][0] * m[3][2] - m[2][2] * m[3][0]));

        Type cof02 = m[1][0] * (m[2][1] * m[3][3] - m[2][3] * m[3][1]) -
                    m[1][1] * (m[2][0] * m[3][3] - m[2][3] * m[3][0]) +
                    m[1][3] * (m[2][0] * m[3][1] - m[2][1] * m[3][0]);

        Type cof03 = -(m[1][0] * (m[2][1] * m[3][2] - m[2][2] * m[3][1]) -
                        m[1][1] * (m[2][0] * m[3][2] - m[2][2] * m[3][0]) +
                        m[1][2] * (m[2][0] * m[3][1] - m[2][1] * m[3][0]));

        Type cof10 = -(m[0][1] * (m[2][2] * m[3][3] - m[2][3] * m[3][2]) -
                        m[0][2] * (m[2][1] * m[3][3] - m[2][3] * m[3][1]) +
                        m[0][3] * (m[2][1] * m[3][2] - m[2][2] * m[3][1]));

        Type cof11 = m[0][0] * (m[2][2] * m[3][3] - m[2][3] * m[3][2]) -
                    m[0][2] * (m[2][0] * m[3][3] - m[2][3] * m[3][0]) +
                    m[0][3] * (m[2][0] * m[3][2] - m[2][2] * m[3][0]);

        Type cof12 = -(m[0][0] * (m[2][1] * m[3][3] - m[2][3] * m[3][1]) -
                        m[0][1] * (m[2][0] * m[3][3] - m[2][3] * m[3][0]) +
                        m[0][3] * (m[2][0] * m[3][1] - m[2][1] * m[3][0]));

        Type cof13 = m[0][0] * (m[2][1] * m[3][2] - m[2][2] * m[3][1]) -
                    m[0][1] * (m[2][0] * m[3][2] - m[2][2] * m[3][0]) +
                    m[0][2] * (m[2][0] * m[3][1] - m[2][1] * m[3][0]);

        Type cof20 = m[0][1] * (m[1][2] * m[3][3] - m[1][3] * m[3][2]) -
                    m[0][2] * (m[1][1] * m[3][3] - m[1][3] * m[3][1]) +
                    m[0][3] * (m[1][1] * m[3][2] - m[1][2] * m[3][1]);

        Type cof21 = -(m[0][0] * (m[1][2] * m[3][3] - m[1][3] * m[3][2]) -
                        m[0][2] * (m[1][0] * m[3][3] - m[1][3] * m[3][0]) +
                        m[0][3] * (m[1][0] * m[3][2] - m[1][2] * m[3][0]));

        Type cof22 = m[0][0] * (m[1][1] * m[3][3] - m[1][3] * m[3][1]) -
                    m[0][1] * (m[1][0] * m[3][3] - m[1][3] * m[3][0]) +
                    m[0][3] * (m[1][0] * m[3][1] - m[1][1] * m[3][0]);

        Type cof23 = -(m[0][0] * (m[1][1] * m[3][2] - m[1][2] * m[3][1]) -
                        m[0][1] * (m[1][0] * m[3][2] - m[1][2] * m[3][0]) +
                        m[0][2] * (m[1][0] * m[3][1] - m[1][1] * m[3][0]));

        Type cof30 = -(m[0][1] * (m[1][2] * m[2][3] - m[1][3] * m[2][2]) -
                        m[0][2] * (m[1][1] * m[2][3] - m[1][3] * m[2][1]) +
                        m[0][3] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]));

        Type cof31 = m[0][0] * (m[1][2] * m[2][3] - m[1][3] * m[2][2]) -
                    m[0][2] * (m[1][0] * m[2][3] - m[1][3] * m[2][0]) +
                    m[0][3] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]);

        Type cof32 = -(m[0][0] * (m[1][1] * m[2][3] - m[1][3] * m[2][1]) -
                        m[0][1] * (m[1][0] * m[2][3] - m[1][3] * m[2][0]) +
                        m[0][3] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]));

        Type cof33 = m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) -
                    m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) +
                    m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);

        // Determinant of the matrix
        Type det = m[0][0] * cof00 + m[0][1] * cof01 + m[0][2] * cof02 + m[0][3] * cof03;
        if (det == 0)
        {
            return identity();
        }

        // Compute the inverse by dividing the adjugate (cofactor matrix transpose) by determinant
        out[0][0] = cof00 / det; out[0][1] = cof10 / det; out[0][2] = cof20 / det; out[0][3] = cof30 / det;
        out[1][0] = cof01 / det; out[1][1] = cof11 / det; out[1][2] = cof21 / det; out[1][3] = cof31 / det;
        out[2][0] = cof02 / det; out[2][1] = cof12 / det; out[2][2] = cof22 / det; out[2][3] = cof32 / det;
        out[3][0] = cof03 / det; out[3][1] = cof13 / det; out[3][2] = cof23 / det; out[3][3] = cof33 / det;

        return out;
    }


};

using Mat4 = Mat4T<f32>;
