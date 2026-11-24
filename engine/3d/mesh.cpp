#include "engine/basic_types.hpp"
#include "engine/util.hpp"
#include <cstddef>
#include <engine/3d/mesh.hpp>

#include <GLFW/glfw3.h>
#include <glad/glad.h>

namespace pkr
{
template <>
void
Mesh<pkr::RiggedVertex>::setupMesh ()
{
    // create buffers/arrays
    glGenVertexArrays (1, &VAO);
    glGenBuffers (1, &VBO);
    glGenBuffers (1, &EBO);
    glGenBuffers (1, &instanceBuffer);

    glBindVertexArray (VAO);
    glBindBuffer (GL_ARRAY_BUFFER, VBO);
    glBufferData (GL_ARRAY_BUFFER, vertices.size () * sizeof (pkr::RiggedVertex), &vertices[0], draw_type);

    glBindBuffer (GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData (GL_ELEMENT_ARRAY_BUFFER, indices.size () * sizeof (unsigned int), &indices[0], draw_type);

    // vertex Positions
    glEnableVertexAttribArray (0);
    glVertexAttribPointer (0, 3, GL_FLOAT, GL_FALSE, sizeof (pkr::RiggedVertex),
                           (void *)offsetof (pkr::RiggedVertex, Position));
    // vertex normals
    glEnableVertexAttribArray (1);
    glVertexAttribPointer (1, 3, GL_FLOAT, GL_FALSE, sizeof (pkr::RiggedVertex),
                           (void *)offsetof (pkr::RiggedVertex, Normal));
    // vertex texture coords
    glEnableVertexAttribArray (2);
    glVertexAttribPointer (2, 2, GL_FLOAT, GL_FALSE, sizeof (pkr::RiggedVertex),
                           (void *)offsetof (pkr::RiggedVertex, TexCoords));
    // vertex tangent
    glEnableVertexAttribArray (3);
    glVertexAttribPointer (3, 3, GL_FLOAT, GL_FALSE, sizeof (pkr::RiggedVertex),
                           (void *)offsetof (pkr::RiggedVertex, Tangent));
    // vertex bitangent
    glEnableVertexAttribArray (4);
    glVertexAttribPointer (4, 3, GL_FLOAT, GL_FALSE, sizeof (pkr::RiggedVertex),
                           (void *)offsetof (pkr::RiggedVertex, Bitangent));
    // color
    glEnableVertexAttribArray (5);
    glVertexAttribPointer (5, 4, GL_FLOAT, GL_FALSE, sizeof (pkr::RiggedVertex), (void *)offsetof (pkr::StaticVertex, Color));

    // ids
    glEnableVertexAttribArray (6);
    glVertexAttribIPointer (6, 4, GL_INT, sizeof (pkr::RiggedVertex), (void *)offsetof (pkr::RiggedVertex, m_BoneIDs));

    // weights
    glEnableVertexAttribArray (7);
    glVertexAttribPointer (7, 4, GL_FLOAT, GL_FALSE, sizeof (pkr::RiggedVertex),
                           (void *)offsetof (pkr::RiggedVertex, m_Weights));

    glBindVertexArray (0);
    glCheckError ();
}

template <>
void
Mesh<pkr::StaticVertex>::setupMesh ()
{
    // create buffers/arrays
    glGenVertexArrays (1, &VAO);
    glGenBuffers (1, &VBO);
    glGenBuffers (1, &EBO);
    glGenBuffers (1, &instanceBuffer);

    glBindVertexArray (VAO);
    glBindBuffer (GL_ARRAY_BUFFER, VBO);
    // std::cerr << "required vertices size: " << vertices.size() << '\n';
    glBufferData (GL_ARRAY_BUFFER, vertices.size () * sizeof (pkr::StaticVertex), &vertices[0], draw_type);

    glBindBuffer (GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData (GL_ELEMENT_ARRAY_BUFFER, indices.size () * sizeof (unsigned int), &indices[0], draw_type);

    // vertex Positions
    glEnableVertexAttribArray (0);
    glVertexAttribPointer (0, 3, GL_FLOAT, GL_FALSE, sizeof (pkr::StaticVertex),
                           (void *)offsetof (pkr::StaticVertex, Position));
    // vertex normals
    glEnableVertexAttribArray (1);
    glVertexAttribPointer (1, 3, GL_FLOAT, GL_FALSE, sizeof (pkr::StaticVertex),
                           (void *)offsetof (pkr::StaticVertex, Normal));
    // vertex texture coords
    glEnableVertexAttribArray (2);
    glVertexAttribPointer (2, 2, GL_FLOAT, GL_FALSE, sizeof (pkr::StaticVertex),
                           (void *)offsetof (pkr::StaticVertex, TexCoords));
    // vertex tangent
    glEnableVertexAttribArray (3);
    glVertexAttribPointer (3, 3, GL_FLOAT, GL_FALSE, sizeof (pkr::StaticVertex),
                           (void *)offsetof (pkr::StaticVertex, Tangent));
    // vertex bitangent
    glEnableVertexAttribArray (4);
    glVertexAttribPointer (4, 3, GL_FLOAT, GL_FALSE, sizeof (pkr::StaticVertex),
                           (void *)offsetof (pkr::StaticVertex, Bitangent));
    // color
    glEnableVertexAttribArray (5);
    glVertexAttribPointer (5, 4, GL_FLOAT, GL_FALSE, sizeof (pkr::StaticVertex), (void *)offsetof (pkr::StaticVertex, Color));

    glBindVertexArray (0);
    glCheckError ();
}
}
