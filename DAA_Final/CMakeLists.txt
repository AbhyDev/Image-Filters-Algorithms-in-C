cmake_minimum_required(VERSION 3.16)

project(ImageProcessor VERSION 0.1 LANGUAGES C CXX)

# ───────────────────────────────────────────────────────────────────────────────
# 1) Enable Qt's AUTOMOC/AUTOUIC/AUTORCC so it picks up .ui files automatically.
# ───────────────────────────────────────────────────────────────────────────────
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# ───────────────────────────────────────────────────────────────────────────────
# 2) Set C and C++ standards
# ───────────────────────────────────────────────────────────────────────────────
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ───────────────────────────────────────────────────────────────────────────────
# 3) Find Qt (prefer Qt6, fall back to Qt5)
# ───────────────────────────────────────────────────────────────────────────────
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

# ───────────────────────────────────────────────────────────────────────────────
# 4) Gather all source files
#    - C++ code: main.cpp, mainwindow.cpp
#    - UI file:    mainwindow.ui   (AUTOUIC will process this)
#    - C code:     helpers.c
#    - Header files (not strictly needed to list, but for clarity)
# ───────────────────────────────────────────────────────────────────────────────
set(CPP_SOURCES
    main.cpp
    mainwindow.cpp
)

set(C_HEADER_FILES
    helpers.h
    bmp.h
    mainwindow.h
)

set(C_SOURCES
    helpers.c
)

# ───────────────────────────────────────────────────────────────────────────────
# 5) Create the executable target for Qt ≥6 / Qt <6
# ───────────────────────────────────────────────────────────────────────────────
if (QT_VERSION_MAJOR GREATER_EQUAL 6)
    qt_add_executable(ImageProcessor
        MANUAL_FINALIZATION
        ${CPP_SOURCES}
        ${C_SOURCES}
        mainwindow.ui
        ${C_HEADER_FILES}
    )
else()
    add_executable(ImageProcessor
        ${CPP_SOURCES}
        ${C_SOURCES}
        mainwindow.ui
        ${C_HEADER_FILES}
    )
endif()

# ───────────────────────────────────────────────────────────────────────────────
# 6) Link against Qt Widgets
# ───────────────────────────────────────────────────────────────────────────────
target_link_libraries(ImageProcessor PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# ───────────────────────────────────────────────────────────────────────────────
# 7) (Optional) Set bundle properties on macOS/iOS, Windows
# ───────────────────────────────────────────────────────────────────────────────
if (${QT_VERSION} VERSION_LESS 6.1.0)
    set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.ImageProcessor)
endif()

set_target_properties(ImageProcessor PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

# ───────────────────────────────────────────────────────────────────────────────
# 8) Install rules (optional)
# ───────────────────────────────────────────────────────────────────────────────
include(GNUInstallDirs)
install(TARGETS ImageProcessor
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

# ───────────────────────────────────────────────────────────────────────────────
# 9) Finalize the executable if using Qt6
# ───────────────────────────────────────────────────────────────────────────────
if (QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(ImageProcessor)
endif()


# ───────────────────────────────────────────────────────────────────────────────
# 10) Bundle required Qt/MinGW DLLs + platform plugin into the output folder
# ───────────────────────────────────────────────────────────────────────────────

# Path to your Qt6/MinGW bin directory (where the shared DLLs reside):
set(QT_BIN_DIR "C:/Qt/6.9.1/mingw_64/bin")

# Path to your Qt6 "platforms" plugins directory:
set(QT_PLATFORMS_DIR "C:/Qt/6.9.1/mingw_64/plugins/platforms")

# List exactly which DLLs you want copied into the executable folder:
set(QT_DEPENDENT_DLL_NAMES
    qt6core.dll
    qt6gui.dll
    qt6widgets.dll
    libgcc_s_seh-1.dll
    # If you encounter missing-DLL errors, add them here (e.g. libwinpthread-1.dll, libstdc++-6.dll)
)

# Copy each required DLL into the same folder as ImageProcessor.exe
foreach(_dll ${QT_DEPENDENT_DLL_NAMES})
    add_custom_command(TARGET ImageProcessor
        POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E echo "  Copying ${_dll}"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${QT_BIN_DIR}/${_dll}"
            "$<TARGET_FILE_DIR:ImageProcessor>/${_dll}"
    )
endforeach()

# Create the "platforms" subdirectory next to the EXE
add_custom_command(TARGET ImageProcessor
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory
        "$<TARGET_FILE_DIR:ImageProcessor>/platforms"
    COMMENT "Creating platforms directory for qwindows.dll"
)

# Copy qwindows.dll into platforms/
add_custom_command(TARGET ImageProcessor
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E echo "  Copying qwindows.dll"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${QT_PLATFORMS_DIR}/qwindows.dll"
        "$<TARGET_FILE_DIR:ImageProcessor>/platforms/qwindows.dll"
)
