// src/pch.h
#pragma once

// --- Standard Library ---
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


// --- Windows / DirectX (THỦ PHẠM GÂY CHẬM BUILD LÀ ĐÂY) ---
#define NOMINMAX
#include <Windows.h>
#include <wrl.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <dxgi.h>

// --- imgui
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_dx11.h>

// --- PhysX
#include <PxPhysicsAPI.h>

// --- Core Utilities ---
#include "ptr.h"
#include "debug/Log.h"
#include "debug/Timer.h"
#include "debug/DebugMath.h"
#include "math/Transform.h"