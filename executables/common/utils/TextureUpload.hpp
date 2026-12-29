#pragma once

#include "LogicalDevice.hpp"
#include "RenderBackend.hpp"

#include <numeric>
#include <vector>

// Uploads every mip level of a CPU texture, as the 2024 engine's RB::CreateTexture did.
// Record it inside a single-time command buffer and keep the returned stage buffer alive until it is submitted.
inline mfa::RB::CreateTextureResult UploadTexture(mfa::AS::Texture const & cpuTexture, VkCommandBuffer commandBuffer)
{
    std::vector<uint8_t> mipLevels(cpuTexture.GetMipCount());
    std::iota(mipLevels.begin(), mipLevels.end(), uint8_t{0});
    return mfa::RB::CreateTexture(
        cpuTexture,
        mfa::LogicalDevice::GetVkDevice(),
        mfa::LogicalDevice::GetPhysicalDevice(),
        commandBuffer,
        static_cast<int>(mipLevels.size()),
        mipLevels.data()
    );
}
