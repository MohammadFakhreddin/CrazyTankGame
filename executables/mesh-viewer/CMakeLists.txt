add_executable(MeshViewer MeshViewerMain.cpp)
set_target_properties(MeshViewer PROPERTIES FOLDER "game")
target_link_libraries(MeshViewer PRIVATE CrazyTankCommon mfa::render)
