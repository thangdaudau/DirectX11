cmake_minimum_required(VERSION 3.27)
project(DirectX11)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_subdirectory(vendor/glfw)
add_subdirectory(vendor/spdlog)

add_library(entt INTERFACE)
target_include_directories(entt INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/vendor/entt/single_include")

set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vendor/imgui")
set(IMGUI_SOURCES
    "${IMGUI_DIR}/imgui.cpp"
    "${IMGUI_DIR}/imgui_demo.cpp"
    "${IMGUI_DIR}/imgui_draw.cpp"
    "${IMGUI_DIR}/imgui_tables.cpp"
    "${IMGUI_DIR}/imgui_widgets.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_glfw.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_dx11.cpp"
)
add_library(imgui STATIC ${IMGUI_SOURCES})
target_include_directories(imgui PUBLIC 
  "${IMGUI_DIR} "
  "${IMGUI_DIR}/backends"
)
target_link_libraries(imgui PRIVATE glfw)

add_subdirectory(vendor/ImGuizmo)
target_link_libraries(imguizmo PRIVATE imgui)


set(PHYSX_INC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vendor/physx/include")
set(PHYSX_DEBUG_LIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vendor/physx/lib/debug")
set(PHYSX_RELEASE_LIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vendor/physx/lib/release")
set(PHYSX_LIB_DIR
    "$<IF:$<CONFIG:Debug>,${PHYSX_DEBUG_LIB_DIR},${PHYSX_RELEASE_LIB_DIR}>"
)
add_library(physx INTERFACE)
target_include_directories(physx INTERFACE ${PHYSX_INC_DIR})
target_link_libraries(physx INTERFACE
    "${PHYSX_LIB_DIR}/PhysXFoundation_64.lib"
    "${PHYSX_LIB_DIR}/PhysXCommon_64.lib"
    "${PHYSX_LIB_DIR}/PhysX_64.lib"
    "${PHYSX_LIB_DIR}/PhysXCooking_64.lib"
    "${PHYSX_LIB_DIR}/PVDRuntime_64.lib"

    "${PHYSX_LIB_DIR}/PhysXExtensions_static_64.lib"
    "${PHYSX_LIB_DIR}/PhysXPvdSDK_static_64.lib"
    "${PHYSX_LIB_DIR}/PhysXCharacterKinematic_static_64.lib"
)



file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
add_executable(${PROJECT_NAME} ${SOURCES})

target_precompile_headers(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/pch.h")
target_include_directories(${PROJECT_NAME} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")

target_compile_options(${PROJECT_NAME} PRIVATE
    /Zi 
    $<$<CONFIG:Debug>:/Od>
    /W4 
    /WX 
    /wd4100
)
target_compile_definitions(${PROJECT_NAME} PRIVATE 
    $<$<CONFIG:Debug>:CORE_DEBUG>
    CORE_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)

target_link_libraries(${PROJECT_NAME}
PUBLIC
    glfw
    spdlog
    entt
    imgui
    imguizmo
PRIVATE
    d3d11
    dxgi
    d3dcompiler
    winmm
    dxguid
    physx
)

# Tự động copy các file DLL của PhysX vào cùng chỗ với file .exe sau khi build xong
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${PHYSX_LIB_DIR}/PhysXFoundation_64.dll"
        "${PHYSX_LIB_DIR}/PhysXCommon_64.dll"
        "${PHYSX_LIB_DIR}/PhysX_64.dll"
        "${PHYSX_LIB_DIR}/PhysXCooking_64.dll"
        "${PHYSX_LIB_DIR}/PVDRuntime_64.dll"
        $<TARGET_FILE_DIR:${PROJECT_NAME}>
    COMMENT "Copying PhysX DLLs to Output..."
)