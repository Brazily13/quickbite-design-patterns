cmake_minimum_required(VERSION 3.16)
project(QuickBite VERSION 2.0.0 LANGUAGES C CXX)

# ---------------------------------------------------------------------------------------------
# QuickBite - Food Ordering & Delivery System
#
#   quickbite_core  static library: the six design patterns (no input/output code)
#   quickbite       console version (same menus as before)
#   quickbite_gui   window version built with Dear ImGui + GLFW (in third_party/, no install)
# ---------------------------------------------------------------------------------------------

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Windows: put the C++ runtime inside the .exe, so it runs on lab PCs that don't have the
# Visual C++ Redistributable installed.
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    set(USE_MSVC_RUNTIME_LIBRARY_DLL OFF CACHE BOOL "" FORCE)   # same for GLFW
endif()

option(QUICKBITE_BUILD_GUI "Build the window version (Dear ImGui)" ON)

# Put both programs in <build>/bin on every system and generator (Visual Studio would otherwise use
# bin/Debug or bin/Release), so VS Code, the README and CI can all use one path.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
foreach(config Debug Release RelWithDebInfo MinSizeRel)
    string(TOUPPER ${config} CONFIG)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${CONFIG} ${CMAKE_BINARY_DIR}/bin)
endforeach()

# compile_commands.json lets VS Code / CLion understand the include paths.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Strict warnings for our own code only (not for third_party).
function(quickbite_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

# ---------------- Core: the patterns ----------------
add_library(quickbite_core STATIC
    src/util/Format.cpp
    src/core/Customer.cpp
    src/core/Notification.cpp
    src/core/OrderManager.cpp
    src/core/SeedData.cpp
    src/menu/addons/AddOn.cpp
    src/menu/factory/MenuCategoryFactory.cpp
    src/menu/factory/CategoryFactories.cpp
    src/order/Cart.cpp
    src/order/Order.cpp
    src/order/state/OrderStates.cpp
    src/notification/CustomerNotifier.cpp
    src/notification/KitchenDisplay.cpp
    src/notification/DriverDispatcher.cpp
    src/notification/SalesReport.cpp
    src/payment/PaymentStrategies.cpp
    src/payment/SplitPayment.cpp
    src/payment/WalletTopUpService.cpp
    src/payment/CheckoutService.cpp
    src/delivery/DeliveryFeeStrategies.cpp
)
target_include_directories(quickbite_core PUBLIC src)
quickbite_warnings(quickbite_core)

# ---------------- Console version ----------------
add_executable(quickbite
    src/console/main.cpp
    src/console/ConsoleUtils.cpp
    src/console/ConsoleApp.cpp
    src/console/CustomerScreen.cpp
    src/console/KitchenScreen.cpp
    src/console/DriverScreen.cpp
    src/console/AdminScreen.cpp
    src/console/LiveFeedObserver.cpp
)
target_link_libraries(quickbite PRIVATE quickbite_core)
quickbite_warnings(quickbite)

# ---------------- Window version ----------------
if(QUICKBITE_BUILD_GUI)
    # GLFW opens the window and reads the mouse/keyboard on Windows, macOS and Linux.
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
    set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
    add_subdirectory(third_party/glfw EXCLUDE_FROM_ALL)

    find_package(OpenGL REQUIRED)

    # Dear ImGui draws the buttons, tables and text with OpenGL.
    add_library(imgui STATIC
        third_party/imgui/imgui.cpp
        third_party/imgui/imgui_draw.cpp
        third_party/imgui/imgui_tables.cpp
        third_party/imgui/imgui_widgets.cpp
        third_party/imgui/backends/imgui_impl_glfw.cpp
        third_party/imgui/backends/imgui_impl_opengl3.cpp
    )
    target_include_directories(imgui PUBLIC third_party/imgui third_party/imgui/backends)
    target_link_libraries(imgui PUBLIC glfw OpenGL::GL)
    if(APPLE)
        target_compile_definitions(imgui PUBLIC GL_SILENCE_DEPRECATION)
    endif()

    # The Poppins font, built into the program (SIL Open Font License, see third_party/fonts).
    add_library(quickbite_fonts STATIC
        third_party/fonts/poppins_regular.cpp
        third_party/fonts/poppins_semibold.cpp
        third_party/fonts/poppins_bold.cpp
    )
    target_include_directories(quickbite_fonts PUBLIC third_party/fonts)

    add_executable(quickbite_gui
        src/gui/main.cpp
        src/gui/Theme.cpp
        src/gui/Widgets.cpp
        src/gui/DishArt.cpp
        src/gui/GuiApp.cpp
        src/gui/GuiCustomerTab.cpp
        src/gui/GuiStaffTabs.cpp
        src/gui/GuiLiveFeed.cpp
    )
    target_link_libraries(quickbite_gui PRIVATE quickbite_core imgui quickbite_fonts)
    quickbite_warnings(quickbite_gui)

    if(WIN32)
        # A normal window app on Windows: no extra black console window behind it.
        set_target_properties(quickbite_gui PROPERTIES WIN32_EXECUTABLE ON)
        if(MSVC)
            target_link_options(quickbite_gui PRIVATE /ENTRY:mainCRTStartup)
        endif()
    endif()
endif()

# Visual Studio solution: F5 starts the window version (or the console one if the GUI is off).
if(QUICKBITE_BUILD_GUI)
    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT quickbite_gui)
else()
    set_property(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR} PROPERTY VS_STARTUP_PROJECT quickbite)
endif()
