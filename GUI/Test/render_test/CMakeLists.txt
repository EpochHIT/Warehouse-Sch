cmake_minimum_required(VERSION 3.10)
project(render_test)

# 设置C++标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# 设置SFML路径
set(SFML_ROOT "G:/SFML/SFML-2.6.2" CACHE PATH "SFML root directory")
set(SFML_INCLUDE_DIR "${SFML_ROOT}/include")
set(SFML_LIBRARY_DIR "${SFML_ROOT}/lib")

# 设置GLEW路径
set(GLEW_INCLUDE_DIR "C:/msys64/mingw64/include")
set(GLEW_LIBRARIES "C:/msys64/mingw64/lib/libglew32.dll.a")

# 设置GLM路径
set(GLM_INCLUDE_DIR "C:/msys64/mingw64/include")

# 添加主项目源文件
set(MAIN_SOURCES
    ${CMAKE_SOURCE_DIR}/../../src/OpenGLRenderer.cpp
    ${CMAKE_SOURCE_DIR}/../../src/SimulationView.cpp
    ${CMAKE_SOURCE_DIR}/../../src/Model.cpp
    ${CMAKE_SOURCE_DIR}/../../src/ModelGenerator.cpp
)

# 添加测试源文件
set(TEST_SOURCES
    ${CMAKE_SOURCE_DIR}/src/main.cpp
)

# 添加头文件目录
include_directories(
    ${CMAKE_SOURCE_DIR}/../../../include
    ${CMAKE_SOURCE_DIR}/../../include
    ${CMAKE_SOURCE_DIR}/include
    ${SFML_INCLUDE_DIR}
    ${GLEW_INCLUDE_DIR}
    ${GLM_INCLUDE_DIR}
)

# 添加库文件目录
link_directories(
    ${SFML_LIBRARY_DIR}
)

# 创建可执行文件
add_executable(${PROJECT_NAME} ${TEST_SOURCES} ${MAIN_SOURCES})

# 链接库
target_link_libraries(${PROJECT_NAME}
    sfml-graphics
    sfml-window
    sfml-system
    ${GLEW_LIBRARIES}
    opengl32
)

# 复制DLL到输出目录
# file(COPY "${SFML_ROOT}/bin/sfml-graphics-2.dll" DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})
# file(COPY "${SFML_ROOT}/bin/sfml-window-2.dll" DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})
# file(COPY "${SFML_ROOT}/bin/sfml-system-2.dll" DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})
# file(COPY "C:/msys64/mingw64/bin/libglew32.dll" DESTINATION ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}) 