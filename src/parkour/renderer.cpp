#pragma once

#include "parkour/renderer.hpp"
#include "parkour/shader.hpp"
#include "parkour/util.hpp"

void Renderer::Draw(Renderable<StaticModel> &r)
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

void Renderer::Draw(Renderable<RiggedModel> &r)
{

    if (r.renderOpts.showBoundaries)
    {
        r.renderOpts.lineShader->use();
        r.renderOpts.lineShader->setMat4("model", r.getWorldTfm());
        r.renderOpts.lineShader->setMat4("view", view);
        r.renderOpts.lineShader->setMat4("projection", projection);

        auto &colliders = r.getModel()->skeleton->posedColliders;
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        for (auto &c : colliders)
        {
            glBindBuffer(GL_ARRAY_BUFFER, c.VBO);
            glBufferSubData(GL_ARRAY_BUFFER, 0, c.vertices.size() * sizeof(StaticVertex), c.vertices.data());
            c.Draw(*r.renderOpts.lineShader, GL_LINES);
        }

        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }

    Shader *shader = r.renderOpts.shader;

    shader->use();

    for (auto &[field, value] : r.renderOpts.uniforms)
        shader->setUniform(field, value);

    std::vector<glm::mat4> &&transforms = animator->GetFinalBoneMatrices();
    for (int i = 0; i < transforms.size(); ++i)
    {
        shader->setMat4("finalBonesMatrices[" + std::to_string(i) + "]", transforms[i]);
    }

    shader->setMat4("model", r.getWorldTfm());
    shader->setMat4("view", view);
    shader->setMat4("projection", projection);
    for (const auto &mesh : r.getModel()->Meshes)
    {
        shader->setUniform("material.meshColor", mesh.baseColor);
        mesh.Draw(*shader, r.renderOpts.format);
        glCheckError();
    }
}
