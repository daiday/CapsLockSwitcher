cmake_minimum_required(VERSION 3.20)
project(CapsLockSwitcher VERSION 1.0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (WIN32)
    add_definitions(-DUNICODE -D_UNICODE)
    add_definitions(-D_WIN32_WINNT=0x0A00)
    if (MSVC)
        add_compile_options(/utf-8)
    endif ()
else ()
    message(FATAL_ERROR "CapsLockSwitcher only supports Windows. This project uses Win32 APIs and cannot be built on other platforms.")
endif ()

# Configure version header
set(APP_NAME "CapsLockSwitcher")
set(VERSION_STRING "${PROJECT_VERSION}")
configure_file("${CMAKE_SOURCE_DIR}/src/Version.h.in" "${CMAKE_BINARY_DIR}/Version.h" @ONLY)

set(SOURCES
        src/main.cpp
        src/App.cpp
        src/KeyboardHook.cpp
        src/TrayIcon.cpp
        src/LayoutSwitcher.cpp
        src/RegistryHelper.cpp
        src/stdafx.cpp
)

set(HEADERS
        src/def.h
        src/App.h
        src/KeyboardHook.h
        src/TrayIcon.h
        src/LayoutSwitcher.h
        src/RegistryHelper.h
        src/Resource.h
        src/stdafx.h
)

set(RESOURCES
        resources/app.rc
)

add_executable(${PROJECT_NAME} WIN32 ${SOURCES} ${HEADERS} ${RESOURCES})

# Precompiled header
if (MSVC)
    target_precompile_headers(${PROJECT_NAME} PRIVATE src/stdafx.h)
endif ()

# Include generated header directory
target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_BINARY_DIR}")

# Use custom manifest for DPI awareness
set_target_properties(${PROJECT_NAME} PROPERTIES
        LINK_FLAGS "/MANIFEST:EMBED /MANIFESTINPUT:${CMAKE_SOURCE_DIR}/resources/app.manifest"
)

target_link_libraries(${PROJECT_NAME}
        PRIVATE
        user32
        shell32
        advapi32
)

set_target_properties(${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE TRUE
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

install(TARGETS ${PROJECT_NAME} RUNTIME DESTINATION .)
