#pragma once

#include "engine/renderer/renderer.hpp"
#include "engine/shader.hpp"
#include "engine/util.hpp"

namespace pkr
{
void
Renderer::Draw (Actor<StaticModel> &r)
{
    Shader *shader = r.ropts.shader;

    shader->use ();
    shader->setMat4 ("model", r.getWorldTfm ());
    shader->setMat4 ("view", view);
    shader->setMat4 ("projection", projection);

    for (auto &[field, value] : r.ropts.uniforms)
        shader->setUniform (field, value);

    for (const auto &mesh : r.getModel ()->meshes)
        {
            shader->setUniform ("material.meshColor", mesh.baseColor);
            mesh.Draw (*shader, r.ropts.format);
            glCheckError ();
        }
}

void
Renderer::Draw (Actor<RiggedModel> &r)
{

    if (r.ropts.showBoundaries)
        {
            r.ropts.lineShader->use ();
            r.ropts.lineShader->setMat4 ("model", r.getWorldTfm ());
            r.ropts.lineShader->setMat4 ("view", view);
            r.ropts.lineShader->setMat4 ("projection", projection);

            auto &colliders = r.getModel ()->rig->posed_vhb;
            glEnable (GL_BLEND);
            glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glPolygonMode (GL_FRONT_AND_BACK, GL_LINE);
            for (auto &c : colliders)
                {
                    c.updateVertices ();
                    c.Draw (*r.ropts.lineShader, GL_LINES);
                }
            glPolygonMode (GL_FRONT_AND_BACK, GL_FILL);
            glDisable (GL_BLEND);
        }

    Shader *shader = r.ropts.shader;

    shader->use ();

    for (auto &[field, value] : r.ropts.uniforms)
        shader->setUniform (field, value);

    std::vector<glm::mat4> &&transforms = r.animator->getTfms ();
    for (int i = 0; i < transforms.size (); ++i)
        {
            shader->setMat4 ("finalBonesMatrices[" + std::to_string (i) + "]", transforms[i]);
        }

    shader->setMat4 ("model", r.getWorldTfm ());
    shader->setMat4 ("view", view);
    shader->setMat4 ("projection", projection);
    for (const auto &mesh : r.getModel ()->meshes)
        {
            shader->setUniform ("material.meshColor", mesh.baseColor);
            mesh.Draw (*shader, r.ropts.format);
            glCheckError ();
        }
}
} // namespace pkr
