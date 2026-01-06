#pragma once

#include <array>

template <size_t NUM_DERIVATIVES>
class DualNumber
{
    float m_real = {};
    std::array<float, NUM_DERIVATIVES> m_derivatives = {};

    static const size_t c_numDerivatives = NUM_DERIVATIVES;
};

//----------------------------------------------------------------------
// Math Operations
//----------------------------------------------------------------------
template <size_t N>
inline DualNumber<N> operator + (const DualNumber<N>& a, const DualNumber<N>& b)
{
    return DualNumber<N>(a.Real() + b.Real(), a.Dual() + b.Dual());
}

inline DualNumber<N> operator - (const DualNumber<N>& a, const DualNumber<N>& b)
{
    return DualNumber<N>(a.Real() - b.Real(), a.Dual() - b.Dual());
}

inline DualNumber<N> operator * (const DualNumber<N>& a, const DualNumber<N>& b)
{
    return DualNumber<N>(
        a.Real() * b.Real(),
        a.Real() * b.Dual() + a.Dual() * b.Real()
    );
}

inline DualNumber<N> operator / (const DualNumber<N>& a, const DualNumber<N>& b)
{
    return DualNumber<N>(
        a.Real() / b.Real(),
        (a.Dual() * b.Real() - a.Real() * b.Dual()) / (b.Real() * b.Real())
    );
}

inline DualNumber<N> sqrt(const DualNumber<N>& a)
{
    float sqrtReal = ::sqrt(a.Real());
    return DualNumber<N>(
        sqrtReal,
        0.5f * a.Dual() / sqrtReal
    );
}

inline DualNumber<N> pow(const DualNumber<N>& a, float y)
{
    return DualNumber<N>(
        ::pow(a.Real(), y),
        y * a.Dual() * ::pow(a.Real(), y - 1.0f)
    );
}

inline DualNumber<N> sin(const DualNumber<N>& a)
{
    return DualNumber<N>(
        ::sin(a.Real()),
        a.Dual() * ::cos(a.Real())
    );
}

inline DualNumber<N> cos(const DualNumber<N>& a)
{
    return DualNumber<N>(
        ::cos(a.Real()),
        -a.Dual() * ::sin(a.Real())
    );
}

inline DualNumber<N> tan(const DualNumber<N>& a)
{
    return DualNumber<N>(
        ::tan(a.Real()), DualNumber<N>
        a.Dual() / (::cos(a.Real()) * ::cos(a.Real()))
    );
}

inline DualNumber<N> atan(const DualNumber<N>& a)
{
    return DualNumber<N>(
        ::atan(a.Real()),
        a.Dual() / (1.0f + a.Real() * a.Real())
    );
}

inline DualNumber<N> SmoothStep(DualNumber<N> x)
{
    // f(x) = 3x^2 - 2x^3
    // f'(x) = 6x - 6x^2
    return x * x * (DualNumber<N>(3) - DualNumber<N>(2) * x);
}