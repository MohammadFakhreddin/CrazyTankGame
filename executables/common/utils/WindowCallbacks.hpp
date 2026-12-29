#pragma once

#include "LogicalDevice.hpp"
#include "UI.hpp"

#include <vulkan/vulkan.h>

// The engine's cameras ask for the size of the window they render to and whether it has input focus.
// This project renders straight to the window, and the window has focus whenever ImGui doesn't.
namespace WindowCallbacks
{
    inline VkExtent2D WindowExtent()
    {
        return mfa::LogicalDevice::GetSurfaceCapabilities().currentExtent;
    }

    inline bool WindowHasFocus()
    {
        return mfa::UI::Instance == nullptr || mfa::UI::Instance->HasFocus() == false;
    }
}
