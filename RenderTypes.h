#pragma once

#include <array>

#include "DualNumbers.h"

enum EDerivs
{
    VertA_X = 0,
    VertA_Y,
    VertA_Z,

    VertB_X,
    VertB_Y,
    VertB_Z,

    VertC_X,
    VertC_Y,
    VertC_Z,

    Count
};

static const size_t c_renderWidth = 6;
static const size_t c_renderHeight = 4;

static const unsigned int c_numDerivs = (unsigned int)EDerivs::Count;

typedef DualNumber<c_numDerivs> TScalar;

template <size_t Width>
using TVec = std::array<TScalar, Width>;

using TVec2 = TVec<2>;
using TVec3 = TVec<3>;
using TVec4 = TVec<4>;

// Indexed by math rules: [y][x] aka [row][column]
// In memory it goes row 0, then row 1, then row 2, and so on.
template <size_t Width, size_t Height>
using TMat = std::array<std::array<TScalar, Width>, Height>;

using TMat4x4 = TMat<4, 4>;
