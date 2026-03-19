cmake_minimum_required(VERSION 3.27)
project(DirectX11)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Ép dùng Static C-Runtime (/MT) để không đánh nhau với thư viện tĩnh của PhysX (.mt)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS ${PROJECT_SOURCE_DIR}/src/*.cpp)
add_executable(${PROJECT_NAME} ${SOURCES})

target_precompile_headers(${PROJECT_NAME} PRIVATE ${PROJECT_SOURCE_DIR}/src/pch.h)
target_include_directories(${PROJECT_NAME} PUBLIC ${PROJECT_SOURCE_DIR}/src)
target_compile_options(${PROJECT_NAME} PRIVATE
    /Zi 
    $<$<CONFIG:Debug>:/Od> # Chỉ tắt tối ưu hóa (/Od) khi ở mode Debug. Release tự động dùng /O2.
    /W4 
    /WX 
    /wd4100
)
# Chỉ define macro DEBUG khi ở mode Debug
target_compile_definitions(${PROJECT_NAME} PRIVATE 
    $<$<CONFIG:Debug>:DEBUG>
)


add_subdirectory(vendor/glfw)
add_subdirectory(vendor/spdlog)


set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vendor/imgui")
set(IMGUIZMO_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vendor/ImGuizmo")
set(IMGUI_SOURCES
    ${IMGUI_DIR}/imgui.cpp
    ${IMGUI_DIR}/imgui_demo.cpp
    ${IMGUI_DIR}/imgui_draw.cpp
    ${IMGUI_DIR}/imgui_tables.cpp
    ${IMGUI_DIR}/imgui_widgets.cpp
    ${IMGUI_DIR}/backends/imgui_impl_glfw.cpp
    ${IMGUI_DIR}/backends/imgui_impl_dx11.cpp
    ${IMGUIZMO_DIR}/ImGuizmo.cpp
)
add_library(imgui STATIC ${IMGUI_SOURCES})
target_include_directories(imgui PUBLIC 
  ${IMGUI_DIR} 
  ${IMGUI_DIR}/backends
  ${IMGUIZMO_DIR}
)
target_link_libraries(imgui PRIVATE glfw)


set(PHYSX_INC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vendor/physx/include")
set(PHYSX_LIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/vendor/physx/lib/debug")
target_include_directories(${PROJECT_NAME} PRIVATE ${PHYSX_INC_DIR})


target_link_libraries(${PROJECT_NAME} PRIVATE
    glfw
    spdlog
    imgui
    d3d11
    dxgi
    d3dcompiler
    winmm
    dxguid

    # PhysX: Import Libraries (Yêu cầu DLL lúc chạy)
    "${PHYSX_LIB_DIR}/PhysXFoundation_64.lib"
    "${PHYSX_LIB_DIR}/PhysXCommon_64.lib"
    "${PHYSX_LIB_DIR}/PhysX_64.lib"
    "${PHYSX_LIB_DIR}/PhysXCooking_64.lib"
    "${PHYSX_LIB_DIR}/PVDRuntime_64.lib"
    
    # PhysX: Static Libraries (Build thẳng vào exe)
    "${PHYSX_LIB_DIR}/PhysXExtensions_static_64.lib"
    "${PHYSX_LIB_DIR}/PhysXPvdSDK_static_64.lib"
    "${PHYSX_LIB_DIR}/PhysXCharacterKinematic_static_64.lib"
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