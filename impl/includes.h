#pragma once
#include <chrono>
#include <ctime>
#include <vector>
#include <Windows.h>
#include <tlhelp32.h>
#include <fstream>
#include <vector>
#include <winternl.h>
#include <cstdint>
#include <DbgHelp.h>
#include <thread>
#include <functional>
#include <map>
#include <algorithm>
#include <numbers>
#include <type_traits>
#include <dwmapi.h>
#include <unordered_set>
#pragma comment(lib, "dbghelp.lib")
#pragma comment(lib, "ntdll.lib")
#pragma comment(lib, "d3dx11.lib")
namespace ch = std::chrono;

#include <d3d11.h>
#include <d3dx11.h>

#include <dependencies/imgui/imgui.h>
#include <dependencies/imgui/imgui_internal.h>

#include <dependencies/imgui/imgui_impl_dx11.h>
#include <dependencies/imgui/imgui_impl_win32.h>
#include <dependencies/imgui/imgui_freetype.h>

#include <dependencies/oxorany/include.h>
#include <dependencies/hexrays/hexrays.h>

#include <workspace/utilities/math.hxx>
#include <workspace/utilities/logger.hxx>

#include <workspace/driver/ia32.h>
#include <workspace/driver/control.h>
#include <workspace/driver/driver.hxx>
auto g_driver = std::make_shared<driver::c_driver>( );

#include <workspace/utilities/crash.hxx>
#include <workspace/utilities/utility.hxx>
#include <workspace/utilities/mutex/mutex.hxx>

#include <workspace/core/game/engine.h>
#include <workspace/core/game/engine/enums.h>
#include <workspace/core/game/engine/structs.h>
#include <workspace/core/game/engine/classes.h>

#include <workspace/core/drawing/render/screen.hxx>
auto g_screen = std::make_shared<screen::c_screen>( );

#include <workspace/core/game/cache/cache.h>
#include <workspace/core/game/engine/functions.hxx>
#include <workspace/core/game/cache/entity.hxx>
#include <workspace/core/game/cache/cache.hxx>
auto g_cache = std::make_shared<cache::c_cache>( );

#include <workspace/core/drawing/visual/visual.hxx>
auto g_visual = std::make_shared<visual::c_visual>( );

#include <workspace/core/drawing/render/render.hxx>
auto g_render = std::make_shared<render::c_render>( );
