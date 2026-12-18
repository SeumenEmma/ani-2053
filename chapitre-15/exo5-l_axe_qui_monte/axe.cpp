#include <iostream>
#include "NKRenderer/Mesh/NkDAELoader.h"

int main()
{
    nkentseu::renderer::NkGLTFMeshData zupMesh;
    nkentseu::renderer::NkGLTFMeshData yupMesh;

    bool zupOK = nkentseu::renderer::LoadDAE(
        nkentseu::NkString("zup.dae"), zupMesh
    );

    bool yupOK = nkentseu::renderer::LoadDAE(
        nkentseu::NkString("yup.dae"), yupMesh
    );

    auto afficher = [](const char* nom, bool ok,
                       const nkentseu::renderer::NkGLTFMeshData& mesh)
    {
        std::cout << nom << " : ";

        if (!ok)
        {
            std::cout << "REFUSE\n";
            return;
        }

        std::cout << mesh.vertices.Size() << " sommets\n";

        for (nkentseu::nk_size i = 0;
             i < mesh.vertices.Size(); ++i)
        {
            const auto& p = mesh.vertices[i].pos;

            std::cout << "("
                      << p.x << ", "
                      << p.y << ", "
                      << p.z << ")\n";
        }
    };

    afficher("zup.dae", zupOK, zupMesh);
    afficher("yup.dae", yupOK, yupMesh);

    return 0;
}