add_executable(CrazyTankGame
    CrazyTankGameMain.cpp
    CrazyTankGameApp.hpp
    CrazyTankGameApp.cpp
    Map.hpp
    Map.cpp
    Layers.hpp
    Tank.hpp
    Tank.cpp
    Bullet.hpp
    Bullet.cpp
    FollowCamera.hpp
    FollowCamera.cpp
    PathFinder.hpp
    PathFinder.cpp
    # The game's own 2D physics (Register/MoveAABB/Raycast API); not the engine's mfa::physics2d.
    physics_2d/AABB2D.hpp
    physics_2d/AABB2D.cpp
    physics_2d/Physics2D.hpp
    physics_2d/Physics2D.cpp
)
set_target_properties(CrazyTankGame PROPERTIES FOLDER "game")
target_include_directories(CrazyTankGame PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_SOURCE_DIR}/physics_2d")
target_link_libraries(CrazyTankGame PRIVATE CrazyTankCommon mfa::render OpenMP::OpenMP_CXX)
