#pragma once

#include "render_pass/DisplayRenderPass.hpp"

#include <glm/glm.hpp>

namespace mfa
{
    class TextOverlayPipeline
    {
    public:

        struct Vertex
        {
            glm::vec2 position{};
            glm::vec2 uv{};
            glm::vec3 color{};
        };

        explicit TextOverlayPipeline(
            std::shared_ptr<mfa::DisplayRenderPass> displayRenderPass,
            std::shared_ptr<mfa::RT::SamplerGroup> sampler
        );

        ~TextOverlayPipeline();

        [[nodiscard]]
        bool IsBinded(mfa::RT::CommandRecordState const& recordState) const;

        void BindPipeline(mfa::RT::CommandRecordState& recordState) const;

        mfa::RT::DescriptorSetGroup CreateDescriptorSet(mfa::RT::GpuTexture const & texture);

    private:

        void CreateDescriptorLayout();
        
        void CreatePipeline();
        
        std::shared_ptr<mfa::DisplayRenderPass> _displayRenderPass{};

        std::shared_ptr<mfa::RT::SamplerGroup> _sampler{};

        std::shared_ptr<mfa::RT::DescriptorPool> _descriptorPool{};

        std::shared_ptr<mfa::RT::DescriptorSetLayoutGroup> _descriptorLayout{};

        std::shared_ptr<mfa::RT::PipelineGroup> _pipeline{};

    };
}