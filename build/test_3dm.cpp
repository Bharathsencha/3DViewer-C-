#include <iostream>
#include "opennurbs.h"

int main(int argc, char** argv) {
    ON_Workspace workspace;
    FILE* archive_fp = ON::OpenFile(argv[1], "rb");
    if (!archive_fp) {
        std::cerr << "Cannot open " << argv[1] << "\n";
        return 1;
    }
    ON_BinaryFile archive(ON::archive_mode::read3dm, archive_fp);
    ON_TextLog error_log;
    ONX_Model model;
    if (model.Read(archive, &error_log)) {
        ONX_ModelComponentIterator it(model, ON_ModelComponent::Type::ModelGeometry);
        for (const ON_ModelComponent* model_component = it.FirstComponent(); nullptr != model_component; model_component = it.NextComponent()) {
            const ON_ModelGeometryComponent* mgc = ON_ModelGeometryComponent::Cast(model_component);
            if (!mgc) continue;
            const ON_Geometry* geo = mgc->Geometry(nullptr);
            if (!geo) continue;
            std::cout << "Geometry type: " << geo->ClassId()->ClassName() << "\n";
            if (geo->HasBrepForm()) {
                ON_Brep* brep = geo->BrepForm();
                if (brep) {
                    std::cout << "  Brep has " << brep->m_F.Count() << " faces\n";
                    int rm_count = 0;
                    for (int fi = 0; fi < brep->m_F.Count(); fi++) {
                        if (brep->m_F[fi].Mesh(ON::mesh_type::render_mesh)) rm_count++;
                    }
                    std::cout << "  Render meshes: " << rm_count << "\n";
                    delete brep;
                }
            } else if (const ON_Mesh* m = ON_Mesh::Cast(geo)) {
                std::cout << "  Mesh has " << m->m_F.Count() << " faces\n";
            }
        }
    }
    ON::CloseFile(archive_fp);
    return 0;
}
