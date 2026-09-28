#pragma once

#include "parkour/renderer.hpp"
#include "parkour/util.hpp"

void Renderer::Draw(Renderable<Model> &r)
{
    Shader *shader = r.renderOpts.shader;

    shader->use();
    shader->setMat4("model", r.getWorldTfm());
    shader->setMat4("view", view);
    shader->setMat4("projection", projection);

    for (auto &[field, value] : r.renderOpts.uniforms)
        shader->setUniform(field, value);

    for (const auto &mesh : r.getModel()->Meshes)
    {
        shader->setUniform("material.meshColor", mesh.baseColor);
        mesh.Draw(*shader, r.renderOpts.format);
        glCheckError();
    }
}

void Renderer::Draw(Renderable<SkinnedModel> &r)
{
    Shader *shader = r.renderOpts.shader;

    shader->use();
    shader->setMat4("model", r.getWorldTfm());
    shader->setMat4("view", view);
    shader->setMat4("projection", projection);

    for (auto &[field, value] : r.renderOpts.uniforms)
        shader->setUniform(field, value);

    std::vector<glm::mat4> &&transforms = animator->GetFinalBoneMatrices();
    for (int i = 0; i < transforms.size(); ++i)
        shader->setMat4("finalBonesMatrices[" + std::to_string(i) + "]", transforms[i]);

    for (const auto &mesh : r.getModel()->Meshes)
    {
        shader->setUniform("material.meshColor", mesh.baseColor);
        mesh.Draw(*shader, r.renderOpts.format);
        glCheckError();
    }
}
