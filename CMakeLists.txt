cmake_minimum_required(VERSION 4.0)
project(DirectX11 CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


# ----------------- Dependencies -----------------
add_subdirectory(vendor/glfw)
add_subdirectory(vendor/spdlog)

# EnTT
add_library(entt INTERFACE)
target_include_directories(entt INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/vendor/entt/single_include")

# ImGui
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
    "${IMGUI_DIR}"
    "${IMGUI_DIR}/backends"
)
target_link_libraries(imgui PRIVATE glfw)

# ImGuizmo
add_subdirectory(vendor/ImGuizmo)
target_link_libraries(imguizmo PRIVATE imgui)


# ----------------- PhysX Configuration -----------------
set(PHYSX_INC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vendor/physx/include")
set(PHYSX_LIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vendor/physx/lib/release")

add_library(physx INTERFACE)
target_include_directories(physx INTERFACE "${PHYSX_INC_DIR}")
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


# ----------------- Main Executable -----------------
file(GLOB_RECURSE ALL_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
set(LIB_SOURCES ${ALL_SOURCES})

set(CORE_LIB ${PROJECT_NAME})
add_library(${CORE_LIB} STATIC ${LIB_SOURCES})
add_executable(test_binary "${CMAKE_CURRENT_SOURCE_DIR}/test/main.cpp")

target_precompile_headers(${CORE_LIB} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/pch.h")
target_precompile_headers(test_binary REUSE_FROM ${CORE_LIB})
target_include_directories(${CORE_LIB} PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")

if(MSVC)
    set(CORE_MSVC_FLAGS /W4 /WX /wd4100 /permissive-)
    target_compile_options(${CORE_LIB} PRIVATE ${CORE_MSVC_FLAGS})
    target_compile_options(test_binary PRIVATE ${CORE_MSVC_FLAGS})
endif()

set(CORE_COMPILE_DEFINITIONS 
    $<$<CONFIG:RelWithDebInfo>:CORE_DEBUG>
    CORE_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)
target_compile_definitions(${CORE_LIB} PRIVATE ${CORE_COMPILE_DEFINITIONS})
target_compile_definitions(test_binary PRIVATE ${CORE_COMPILE_DEFINITIONS})

target_link_libraries(${CORE_LIB}
PUBLIC
    glfw
    spdlog
    entt
    imgui
    imguizmo
    physx
PRIVATE
    d3d11
    dxgi
    d3dcompiler
    winmm
    dxguid
)

target_link_libraries(test_binary
PRIVATE
    ${CORE_LIB}
)


# ----------------- Post-Build DLL Copy -----------------
# Dùng generator expression trực tiếp để copy đúng DLL theo Debug/Release
add_custom_command(TARGET ${CORE_LIB} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${PHYSX_LIB_DIR}/PhysXFoundation_64.dll"
        "${PHYSX_LIB_DIR}/PhysXCommon_64.dll"
        "${PHYSX_LIB_DIR}/PhysX_64.dll"
        "${PHYSX_LIB_DIR}/PhysXCooking_64.dll"
        "${PHYSX_LIB_DIR}/PVDRuntime_64.dll"
        "$<TARGET_FILE_DIR:${CORE_LIB}>"
    COMMENT "Copying PhysX DLLs to target directory..."
)