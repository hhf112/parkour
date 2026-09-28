#pragma once
#include "parkour/basic_types.hpp"
#include "parkour/shader.hpp"

#include <string>

#define glCheckError() util::glCheckError_(__FILE__, __LINE__)

namespace util
{

GLenum glCheckError_(const char *file, int line);
std::string TexTypeToStr(TextureType type);
TextureType StrToTexType(const std::string &str);
glm::mat4 getEulerTfm(glm::vec3 pos, glm::vec3 scale, glm::vec3 rot);

} // namespace util
