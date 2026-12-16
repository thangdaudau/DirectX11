// src/pch.h
#pragma once

// --- Standard Library ---
#include <filesystem>
#include <iostream>
#include <ranges>
#include <print>
#include <memory>
#include <utility>
#include <algorithm>
#include <functional>
#include <string>
#include <sstream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <cmath>
#include <cstdint>
#include <concepts>
#include <type_traits>
#include <map>
#include <set>
#include <random>
#include <queue>
#include <deque>
#include <stack>
#include <chrono>
#include <cassert>

// --- Windows / DirectX (THỦ PHẠM GÂY CHẬM BUILD LÀ ĐÂY) ---
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>
#include <wrl.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <dxgi.h>

// GLFW
#include <GLFW/glfw3.h>
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h> 

// ECS
#include <entt/entt.hpp>

// --- imgui
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_dx11.h>

// --- PhysX
#include <PxPhysicsAPI.h>

// --- Core Base & Utilities ---
#include "base/UUID.h"
#include "base/Log.h"
#include "base/Timer.h"
#include "base/TypeInfo.h"
#include "base/Assert.h"
#include "base/Input.h"