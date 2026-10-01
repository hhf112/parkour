
#include <assimp/material.h>
#include <assimp/postprocess.h>

#include "parkour/basic_types.hpp"
#include "parkour/model_loader.hpp"
#include "parkour/util.hpp"

#include <iostream>

std::shared_ptr<Material> ModelLoader::loadMaterials(aiMesh *mesh, const aiScene *scene, glm::vec4 &baseColor_,
                                                     const std::string &modelname)
{
    aiMaterial *material = scene->mMaterials[mesh->mMaterialIndex];
    aiColor4D baseColor(1.0f, 1.0f, 1.0f, 1.0f);

    // PBR base color (glTF2, etc.)
    if (material->Get(AI_MATKEY_BASE_COLOR, baseColor) != AI_SUCCESS)
    {
        // fallback for older formats (OBJ, FBX, etc.)
        material->Get(AI_MATKEY_COLOR_DIFFUSE, baseColor);
    }
    baseColor_ = glm::vec4{baseColor.r, baseColor.g, baseColor.b, baseColor.a};

    std::vector<Texture *> textures;
    Texture *diffuseMap =
        loadMaterialTextures(scene, material, aiTextureType_DIFFUSE, Texture::Type::DIFFUSE);
    if (!diffuseMap)
    {
        GLuint tex;
        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);

        unsigned char white[4] = {255, 255, 255, 255};
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, white);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    }

    Texture *specularMap =
        loadMaterialTextures(scene, material, aiTextureType_SPECULAR, Texture::Type::SPECULAR);
    Texture *normalMap =
        loadMaterialTextures(scene, material, aiTextureType_NORMALS, Texture::Type::NORMAL);
    Texture *heightMap =
        loadMaterialTextures(scene, material, aiTextureType_HEIGHT, Texture::Type::HEIGHT);
    m_resources->materials.emplace_back(std::make_shared<Material>(diffuseMap, specularMap, normalMap, nullptr));

    glCheckError();
    return m_resources->materials[m_resources->materials.size() - 1];
}

Texture *ModelLoader::loadMaterialTextures(const aiScene *scene, aiMaterial *mat, aiTextureType type,
                                           Texture::Type typeName)
{
    Texture *texture = nullptr;
    if (mat->GetTextureCount(type) == 0)
        return texture;

    aiString str;
    mat->GetTexture(type, 0, &str);
    std::string path = str.C_Str();
    path = curDir + path;

    if (path[0] == '*')
    {
        unsigned int textureIndex = std::stoi(&str.C_Str()[1]);
        texture = &m_resources->textures[path];
        texture->id = textureFromEmbedding(scene, textureIndex);
        texture->type = typeName;
    }
    else
    {
        if (m_resources->textures.contains(path))
        {
            texture = &m_resources->textures[path];
        }
        else
        {
            texture = &m_resources->textures[path];
            texture->id = textureFromFile(str.C_Str());
            texture->type = typeName;
        }
    }

    glCheckError();
    return texture;
}

unsigned int ModelLoader::textureFromEmbedding(const aiScene *scene, unsigned int index)
{
    aiTexture *assimpTexture = scene->mTextures[index];

    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    if (assimpTexture->mHeight == 0)
    {
        int width, height, nrComponents;
        unsigned char *data = stbi_load_from_memory(reinterpret_cast<unsigned char *>(assimpTexture->pcData),
                                                    assimpTexture->mWidth, &width, &height, &nrComponents, 0);

        if (data)
        {
            GLenum format = (nrComponents == 4) ? GL_RGBA : GL_RGB;
            glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);
            stbi_image_free(data);
        }
    }
    else
    {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, assimpTexture->mWidth, assimpTexture->mHeight, 0, GL_BGRA,
                     GL_UNSIGNED_BYTE, assimpTexture->pcData);
        glGenerateMipmap(GL_TEXTURE_2D);
    }

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    return textureID;
}

unsigned int ModelLoader::textureFromFile(const std::string &path, bool gamma)
{
    unsigned int textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;
    unsigned char *data = stbi_load(path.c_str(), &width, &height, &nrComponents, 0);
    if (data)
    {
        GLenum format;

        switch (nrComponents)
        {
        case 1:
            format = GL_RED;
            break;
        case 2:
            format = GL_RG;
            break;
        case 3:
            format = GL_RGB;
            break;
        case 4:
            format = GL_RGBA;
            break;
        default:
            stbi_image_free(data);
            std::cerr << "ERROR: found " << nrComponents << " components.\nUnsupported number of image channels.\n";
            return -1;
        }

        glBindTexture(GL_TEXTURE_2D, textureID);
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    }
    else
    {
        std::cerr << stbi_failure_reason() << '\n';
        std::cout << "ERROR:Texture failed to load at path: " << path << std::endl;
    }

    glCheckError();
    return textureID;
}

unsigned int ModelLoader::loadCubeMapFromFile(const std::string &path)
{
    unsigned int textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_CUBE_MAP, textureID);

    int width, height, nrChannels;
    unsigned char *data = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);
    if (data)
    {

        GLenum format;

        switch (nrChannels)
        {
        case 1:
            format = GL_RED;
            break;
        case 2:
            format = GL_RG;
            break;
        case 3:
            format = GL_RGB;
            break;
        case 4:
            format = GL_RGBA;
            break;
        default:
            stbi_image_free(data);
            std::cerr << "ERROR: found " << nrChannels << " components.\nUnsupported number of image channels.\n";
            return -1;
        }
        int faceHeight = height / 3, faceWidth = width / 4;

        assert(faceWidth == faceHeight);

        // +X
        std::vector<unsigned char> facePixles =
            getFacePixels(2 * faceWidth, faceHeight, faceWidth, faceHeight, data, width, height, nrChannels);
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X, 0, format, faceWidth, faceHeight, 0, format, GL_UNSIGNED_BYTE,
                     facePixles.data());

        //-X
        facePixles = getFacePixels(0, faceHeight, faceWidth, faceHeight, data, width, height, nrChannels);
        glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_X, 0, format, faceWidth, faceHeight, 0, format, GL_UNSIGNED_BYTE,
                     facePixles.data());

        //+Y
        facePixles = getFacePixels(faceWidth, 0, faceWidth, faceHeight, data, width, height, nrChannels);
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_Y, 0, format, faceWidth, faceHeight, 0, format, GL_UNSIGNED_BYTE,
                     facePixles.data());

        //-Y
        facePixles = getFacePixels(faceWidth, 2 * faceHeight, faceWidth, faceHeight, data, width, height, nrChannels);
        glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_Y, 0, format, faceWidth, faceHeight, 0, format, GL_UNSIGNED_BYTE,
                     facePixles.data());

        //+Z
        facePixles = getFacePixels(faceWidth, faceHeight, faceWidth, faceHeight, data, width, height, nrChannels);
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_Z, 0, format, faceWidth, faceHeight, 0, format, GL_UNSIGNED_BYTE,
                     facePixles.data());

        //-Z
        facePixles = getFacePixels(3 * faceWidth, faceHeight, faceWidth, faceHeight, data, width, height, nrChannels);
        glTexImage2D(GL_TEXTURE_CUBE_MAP_NEGATIVE_Z, 0, format, faceWidth, faceHeight, 0, format, GL_UNSIGNED_BYTE,
                     facePixles.data());

        stbi_image_free(data);

        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    }
    else
    {
        std::cout << "Cubemap tex failed to load at path: " << path << std::endl;
        stbi_image_free(data);
    }

    glCheckError();
    return textureID;
}

std::vector<unsigned char> ModelLoader::getFacePixels(int faceX, int faceY, int faceWidth, int faceHeight,
                                                      const unsigned char *data, int width, int height,
                                                      uint8_t channels)
{
    std::vector<unsigned char> facePixels;
    facePixels.resize(faceWidth * faceHeight * channels);

    for (int y = 0; y < faceHeight; y++)
    {
        const unsigned char *src = data + ((y + faceY) * width + faceX) * channels;
        unsigned char *dst = facePixels.data() + y * faceWidth * channels;
        memcpy(dst, src, faceWidth * channels);
    }
    return facePixels;
}
