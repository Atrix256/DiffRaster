#pragma once

#include <array>
#include <cmath>

template <size_t NUM_DERIVATIVES>
class DualNumber
{
public:
    DualNumber()
    {
    }

    DualNumber(float real, unsigned int whichDerivative = NUM_DERIVATIVES)
        : m_real(real)
    {
        if (whichDerivative < NUM_DERIVATIVES)
            m_dual[whichDerivative] = 1.0f;
    }

    float m_real = {};
    std::array<float, NUM_DERIVATIVES> m_dual = {};

    static const size_t c_numDerivatives = NUM_DERIVATIVES;
};

//----------------------------------------------------------------------
// Scalar Math Operations
//----------------------------------------------------------------------
template <size_t N>
inline DualNumber<N> operator + (const DualNumber<N>& a, const DualNumber<N>& b)
{
    DualNumber<N> ret;
    ret.m_real = a.m_real + b.m_real;
    for (size_t i = 0; i < N; ++i)
        ret.m_dual[i] = a.m_dual[i] + b.m_dual[i];
    return ret;
}

template <size_t N>
inline DualNumber<N> operator - (const DualNumber<N>& a, const DualNumber<N>& b)
{
    DualNumber<N> ret;
    ret.m_real = a.m_real - b.m_real;
    for (size_t i = 0; i < N; ++i)
        ret.m_dual[i] = a.m_dual[i] - b.m_dual[i];
    return ret;
}

template <size_t N>
inline DualNumber<N> operator * (const DualNumber<N>& a, const DualNumber<N>& b)
{
    DualNumber<N> ret;
    ret.m_real = a.m_real * b.m_real;
    for (size_t i = 0; i < N; ++i)
        ret.m_dual[i] = a.m_real * b.m_dual[i] + a.m_dual[i] * b.m_real;
    return ret;
}

template <size_t N>
inline DualNumber<N> operator / (const DualNumber<N>& a, const DualNumber<N>& b)
{
    DualNumber<N> ret;
    ret.m_real = a.m_real / b.m_real;
    for (size_t i = 0; i < N; ++i)
        ret.m_dual[i] = (a.m_dual[i] * b.m_real - a.m_real * b.m_dual[i]) / (b.m_real * b.m_real);
    return ret;
}

template <size_t N>
inline DualNumber<N> sqrt(const DualNumber<N>& a)
{
    float sqrtReal = std::sqrt(a.m_real);
    DualNumber<N> ret;
    ret.m_real = sqrtReal;
    for (size_t i = 0; i < N; ++i)
        ret.m_dual[i] = 0.5f * a.m_dual[i] / sqrtReal;
    return ret;
}

template <size_t N>
inline DualNumber<N> pow(const DualNumber<N>& a, float y)
{
    DualNumber<N> ret;
    ret.m_real = std::pow(a.Real(), y);
    for (size_t i = 0; i < N; ++i)
        ret.m_dual[i] = y * a.m_dual[i] * std::pow(a.m_real, y - 1.0f);
    return ret;
}

template <size_t N>
inline DualNumber<N> sin(const DualNumber<N>& a)
{
    DualNumber<N> ret;
    ret.m_real = std::sin(a.m_real);
    for (size_t i = 0; i < N; ++i)
        ret.m_dual[i] = a.m_dual[i] * std::cos(a.m_real);
    return ret;
}

template <size_t N>
inline DualNumber<N> cos(const DualNumber<N>& a)
{
    DualNumber<N> ret;
    ret.m_real = std::cos(a.m_real);
    for (size_t i = 0; i < N; ++i)
        ret.m_dual[i] = -a.m_dual[i] * std::sin(a.m_real);
    return ret;
}

template <size_t N>
inline DualNumber<N> tan(const DualNumber<N>& a)
{
    DualNumber<N> ret;
    ret.m_real = std::tan(a.m_real);
    for (size_t i = 0; i < N; ++i)
        ret.m_dual[i] = a.m_dual[i] / (std::cos(a.m_real) * std::cos(a.m_real));
    return ret;
}

template <size_t N>
inline DualNumber<N> atan(const DualNumber<N>& a)
{
    DualNumber<N> ret;
    ret.m_real = std::atan(a.m_real);
    for (size_t i = 0; i < N; ++i)
        ret.m_dual[i] = a.m_dual[i] / (1.0f + a.m_real * a.m_real);
    return ret;
}

template <size_t N>
inline DualNumber<N> SmoothStep(DualNumber<N> x)
{
    // f(x) = 3x^2 - 2x^3
    // f'(x) = 6x - 6x^2
    return x * x * (DualNumber<N>(3) - DualNumber<N>(2) * x);
}

//----------------------------------------------------------------------
// Vector and Matrix Math Operations
//----------------------------------------------------------------------

template <size_t NDerivs, size_t NVecSize>
inline DualNumber<NDerivs> Dot(const std::array<DualNumber<NDerivs>, NVecSize>& A, const std::array<DualNumber<NDerivs>, NVecSize>& B)
{
    DualNumber<NDerivs> ret;
    for (size_t i = 0; i < NVecSize; ++i)
        ret = ret + A[i] * B[i];
    return ret;
}

template <size_t NDerivs, size_t Width, size_t Height>
inline std::array<DualNumber<NDerivs>, Height> Multiply(const std::array<DualNumber<NDerivs>, Width>& vec, const std::array<std::array<DualNumber<NDerivs>, Height>, Width>& mat)
{
    std::array<DualNumber<NDerivs>, Height> ret;

    for (size_t outIndex = 0; outIndex < Height; ++outIndex)
    {
        ret[outIndex] = DualNumber<NDerivs>(0.0f);

        for (size_t readIndex = 0; readIndex < Width; ++readIndex)
            ret[outIndex] = ret[outIndex] + vec[readIndex] * mat[readIndex][outIndex];
    }

    return ret;
}

template <size_t NDerivs>
inline std::array<DualNumber<NDerivs>, 4> Project(const std::array<DualNumber<NDerivs>, 4>& vec, const std::array<std::array<DualNumber<NDerivs>, 4>, 4>& mat)
{
    std::array<DualNumber<NDerivs>, 4> ret = Multiply(vec, mat);
    ret[0] = ret[0] / ret[3];
    ret[1] = ret[1] / ret[3];
    ret[2] = ret[2] / ret[3];
    ret[3] = ret[3] / ret[3];
    return ret;
}
