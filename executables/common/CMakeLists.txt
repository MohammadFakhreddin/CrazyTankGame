# Render utilities from the 2024 engine that only this project uses: the flat-shading, line, point and
# text-overlay pipelines, and the mesh, line, point and Consolas font renderers. They load their shaders
# from this project's assets/shaders. They stay here until they are moved into the engine's shared module.

add_library(CrazyTankCommon STATIC
    pipeline/FlatShadingPipeline.hpp
    pipeline/FlatShadingPipeline.cpp
    pipeline/LinePipeline.hpp
    pipeline/LinePipeline.cpp
    pipeline/PointPipeline.hpp
    pipeline/PointPipeline.cpp
    pipeline/TextOverlayPipeline.hpp
    pipeline/TextOverlayPipeline.cpp
    utils/ConsolasFontRenderer.hpp
    utils/ConsolasFontRenderer.cpp
    utils/LineRenderer.hpp
    utils/LineRenderer.cpp
    utils/MeshInstance.hpp
    utils/MeshInstance.cpp
    utils/MeshRenderer.hpp
    utils/MeshRenderer.cpp
    utils/PointRenderer.hpp
    utils/PointRenderer.cpp
    utils/TextureUpload.hpp
    utils/WindowCallbacks.hpp
)
set_target_properties(CrazyTankCommon PROPERTIES FOLDER "game")
target_include_directories(CrazyTankCommon PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(CrazyTankCommon PUBLIC mfa::render)
