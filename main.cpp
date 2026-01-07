#include <stdio.h>

#include "DualNumbers.h"

enum class EDerivs : unsigned int
{
    VertA_X,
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

static const unsigned int c_numDerivs = (unsigned int)EDerivs::Count;

typedef DualNumber<c_numDerivs> TDualNumber;

int main(int argc, char** argv)
{
    TDualNumber test;

    return 0;
}