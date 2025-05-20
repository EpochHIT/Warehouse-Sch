# filepath: d:\CodeMaster\GitHub\Warehouse-sch\GUI\CMakeLists.txt
cmake_minimum_required(VERSION 3.15)
project(WarehouseSimulation VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# 设置MSYS2路径
set(MSYS2_ROOT "C:/msys64/mingw64")
set(SFML_ROOT "${MSYS2_ROOT}")
set(SFML_INCLUDE_DIR "${SFML_ROOT}/include")
set(SFML_LIBRARY_DIR "${SFML_ROOT}/lib")

# 设置GLEW路径
set(GLEW_ROOT "${MSYS2_ROOT}")
set(GLEW_INCLUDE_DIRS "${GLEW_ROOT}/include")
set(GLEW_LIBRARIES "${GLEW_ROOT}/lib/libglew32.dll.a")

# 设置GLM路径
set(GLM_ROOT "${MSYS2_ROOT}")
set(GLM_INCLUDE_DIRS "${GLM_ROOT}/include")

# 设置MSYS2特定的编译器标志
if(MSYS)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")
endif()

# 查找必要的包
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)
find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(GLM REQUIRED)

# 添加源文件
file(GLOB_RECURSE SOURCES "src/*.cpp")

# 添加头文件目录
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${OPENGL_INCLUDE_DIR}
    ${GLEW_INCLUDE_DIRS}
    ${GLM_INCLUDE_DIRS}
    ${SFML_INCLUDE_DIR}
)

# 创建可执行文件
add_executable(${PROJECT_NAME} ${SOURCES})

# 链接库
target_link_libraries(${PROJECT_NAME}
    ${SFML_LIBRARY_DIR}/sfml-graphics
    ${SFML_LIBRARY_DIR}/sfml-window
    ${SFML_LIBRARY_DIR}/sfml-system
    ${OPENGL_LIBRARIES}
    ${GLEW_LIBRARIES}
)

# 复制资源文件
file(COPY ${CMAKE_SOURCE_DIR}/resources DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})

# 复制DLL文件
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${GLEW_ROOT}/bin/glew32.dll"
        $<TARGET_FILE_DIR:${PROJECT_NAME}>
)

# 添加编译选项
target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)

# 设置调试信息
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g")
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")

# 安装目标
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)

install(DIRECTORY ${CMAKE_SOURCE_DIR}/resources
    DESTINATION bin
)

# 启用测试
enable_testing()
