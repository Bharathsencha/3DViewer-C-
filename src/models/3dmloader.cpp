#include "3dmloader.h"
#include <QFileInfo>
#include <QDebug>
#include "opennurbs.h"

std::shared_ptr<Mesh> Rhino3dmLoader::load(const QString& filePath) {
    if (!QFileInfo::exists(filePath)) {
        qWarning() << "3DM file not found:" << filePath;
        return nullptr;
    }

    ON_String on_filename = filePath.toStdString().c_str();

    FILE* archive_fp = ON::OpenFile(on_filename, "rb");
    if (!archive_fp) {
        qWarning() << "Cannot open 3DM file:" << filePath;
        return nullptr;
    }

    ON_BinaryFile archive(ON::archive_mode::read3dm, archive_fp);

    auto mesh = std::make_shared<Mesh>();
    mesh->displayName = QFileInfo(filePath).fileName();

    ONX_Model model;
    
    // Create a text log for errors
    ON_TextLog error_log;
    
    if (model.Read(archive, &error_log)) {
        // Successfully read model, extract meshes
        
        // Count total estimated vertices to reserve space
        int total_vertices = 0;
        int total_faces = 0;
        
        ONX_ModelComponentIterator it(model, ON_ModelComponent::Type::ModelGeometry);
        for (const ON_ModelComponent* model_component = it.FirstComponent(); nullptr != model_component; model_component = it.NextComponent()) {
            const ON_ModelGeometryComponent* mgc = ON_ModelGeometryComponent::Cast(model_component);
            if (!mgc) continue;
            const ON_Geometry* geo = mgc->Geometry(nullptr);
            if (!geo) continue;
            
            if (geo->HasBrepForm()) {
                ON_Brep* brep = geo->BrepForm();
                if (brep) {
                    for (int fi = 0; fi < brep->m_F.Count(); fi++) {
                        const ON_Mesh* m = brep->m_F[fi].Mesh(ON::mesh_type::render_mesh);
                        if (m) {
                            total_vertices += m->m_V.Count();
                            total_faces += m->m_F.Count();
                        }
                    }
                    delete brep;
                }
            } else if (const ON_Mesh* m = ON_Mesh::Cast(geo)) {
                total_vertices += m->m_V.Count();
                total_faces += m->m_F.Count();
            }
        }
        
        mesh->vertices.reserve(total_faces * 3 * 3);
        mesh->normals.reserve(total_faces * 3 * 3);
        
        // Extract geometry
        ONX_ModelComponentIterator it2(model, ON_ModelComponent::Type::ModelGeometry);
        for (const ON_ModelComponent* model_component = it2.FirstComponent(); nullptr != model_component; model_component = it2.NextComponent()) {
            const ON_ModelGeometryComponent* mgc = ON_ModelGeometryComponent::Cast(model_component);
            if (!mgc) continue;
            const ON_Geometry* geo = mgc->Geometry(nullptr);
            if (!geo) continue;
            
            auto extract_mesh = [&](const ON_Mesh* m) {
                if (!m) return;
                if (m->m_V.Count() <= 0 || m->m_F.Count() <= 0) return;
                
                bool has_normals = m->HasVertexNormals();
                
                for (int fi = 0; fi < m->m_F.Count(); fi++) {
                    const ON_MeshFace& f = m->m_F[fi];
                    
                    // Always triangulate (quads become 2 triangles)
                    int vi[4] = {f.vi[0], f.vi[1], f.vi[2], f.vi[3]};
                    
                    // First triangle
                    for (int j = 0; j < 3; j++) {
                        ON_3dPoint p = m->m_V[vi[j]];
                        mesh->vertices.append(p.x);
                        mesh->vertices.append(p.y);
                        mesh->vertices.append(p.z);
                        
                        if (has_normals) {
                            ON_3dVector n = m->m_N[vi[j]];
                            mesh->normals.append(n.x);
                            mesh->normals.append(n.y);
                            mesh->normals.append(n.z);
                        }
                    }
                    
                    // Second triangle for quads
                    if (vi[2] != vi[3]) {
                        int vi2[3] = {vi[0], vi[2], vi[3]};
                        for (int j = 0; j < 3; j++) {
                            ON_3dPoint p = m->m_V[vi2[j]];
                            mesh->vertices.append(p.x);
                            mesh->vertices.append(p.y);
                            mesh->vertices.append(p.z);
                            
                            if (has_normals) {
                                ON_3dVector n = m->m_N[vi2[j]];
                                mesh->normals.append(n.x);
                                mesh->normals.append(n.y);
                                mesh->normals.append(n.z);
                            }
                        }
                    }
                }
            };
            
            if (geo->HasBrepForm()) {
                ON_Brep* brep = geo->BrepForm();
                if (brep) {
                    for (int fi = 0; fi < brep->m_F.Count(); fi++) {
                        const ON_Mesh* m = brep->m_F[fi].Mesh(ON::mesh_type::render_mesh);
                        if (m) extract_mesh(m);
                    }
                    delete brep;
                }
            } else if (const ON_Mesh* m = ON_Mesh::Cast(geo)) {
                extract_mesh(m);
            }
        }
    } else {
        qWarning() << "Failed to read 3DM model data:" << filePath;
    }

    ON::CloseFile(archive_fp);

    if (mesh->vertices.isEmpty()) {
        qWarning() << "No mesh data extracted from 3DM file:" << filePath;
        return nullptr;
    }

    if (mesh->normals.isEmpty() || mesh->normals.size() != mesh->vertices.size()) {
        mesh->computeFaceNormals();
    }
    mesh->computeBoundingBox();

    return mesh;
}
