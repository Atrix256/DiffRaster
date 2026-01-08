// for STB
#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <vector>
#include <direct.h>

#include "RenderTypes.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb/stb_image_write.h"

// Assumed to be a triangle list
static const TVec4 c_vertices[3] =
{
    TVec4{ TScalar(0.0f, EDerivs::VertA_X), TScalar(0.0f, EDerivs::VertA_Y), TScalar(0.0f, EDerivs::VertA_Z), TScalar(1.0f) },
    TVec4{ TScalar(1.0f, EDerivs::VertB_X), TScalar(0.0f, EDerivs::VertB_Y), TScalar(0.0f, EDerivs::VertB_Z), TScalar(1.0f) },
    TVec4{ TScalar(0.0f, EDerivs::VertC_X), TScalar(1.0f, EDerivs::VertC_Y), TScalar(0.0f, EDerivs::VertC_Z), TScalar(1.0f) }
};

static const TMat4x4 c_ViewProjMtx =
{
    TVec4{ TScalar(2.414213f), TScalar(0.0f), TScalar(0.0f), TScalar(0.0f) },
    TVec4{ TScalar(0.0f), TScalar(2.414213f), TScalar(0.0f), TScalar(0.0f) },
    TVec4{ TScalar(0.0f), TScalar(0.0f), TScalar(-0.0001f), TScalar(0.09901f) },
    TVec4{ TScalar(0.0f), TScalar(0.0f), TScalar(1.0f), TScalar(10.0f) }
};

int main(int argc, char** argv)
{
    _mkdir("out");

    // Transform the triangle from world space into fractional pixel coordinates
    TVec2 transformedVertices[_countof(c_vertices)];
    for (size_t vertexIndex = 0; vertexIndex < _countof(c_vertices); ++vertexIndex)
    {
        // transform from world space into [-1,1]^2
        TVec4 vertex = Project(c_vertices[vertexIndex], c_ViewProjMtx);

        // convert from [-1,1]^2 into [0, c_renderWidth), [0, c_renderHeight)
        // Add half a pixel since the data is in the center of the pixel
        transformedVertices[vertexIndex][0] = (vertex[0] * TScalar(0.5f) + TScalar(0.5f)) * TScalar(float(c_renderWidth - 1)) + TScalar(0.5f);
        transformedVertices[vertexIndex][1] = (vertex[1] * TScalar(0.5f) + TScalar(0.5f)) * TScalar(float(c_renderHeight - 1)) + TScalar(0.5f);
    }

    // Rasterize
    std::vector<unsigned char> pixels(c_renderWidth * c_renderHeight * 4, 0);
    for (size_t pixelIndex = 0; pixelIndex < c_renderWidth * c_renderHeight; ++pixelIndex)
    {
        unsigned char* pixel = &pixels[pixelIndex * 4];

        for (size_t triangleIndex = 0; triangleIndex < _countof(c_vertices) / 3; ++triangleIndex)
        {
            float Ax = transformedVertices[triangleIndex * 3 + 0][0].m_real;
            float Ay = transformedVertices[triangleIndex * 3 + 0][1].m_real;

            float Bx = transformedVertices[triangleIndex * 3 + 1][0].m_real;
            float By = transformedVertices[triangleIndex * 3 + 1][1].m_real;

            float Cx = transformedVertices[triangleIndex * 3 + 2][0].m_real;
            float Cy = transformedVertices[triangleIndex * 3 + 2][1].m_real;

            float Px = float(pixelIndex % c_renderWidth) + 0.5f;
            float Py = float(pixelIndex / c_renderWidth) + 0.5f;
        }
    }

    // Save out the rasterization mask
    stbi_write_png("out/0_rasterize.png", (int)c_renderWidth, (int)c_renderHeight, 4, pixels.data(), 0);

    // TODO: write gradient images!

    return 0;
}

/*
TODO:
* take care with the half pixel offset
* different stages can use different dual numbers, don't need vertex diffs in shading for instance. can combine manually.
*/
