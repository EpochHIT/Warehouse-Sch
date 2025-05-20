# 项目依赖说明文档

## 1. 环境要求

- Windows 10 或更高版本
- MSYS2 MinGW 64-bit 环境
- CMake 3.10 或更高版本
- MinGW-w64 GCC 13.1.0 或更高版本

## 2. 必需依赖库

### 2.1 SFML 2.6.2

- 用于图形渲染和窗口管理
- 需要 MinGW 版本
- 默认安装路径：`G:/SFML/SFML-2.6.2`

### 2.2 GLEW (OpenGL Extension Wrangler Library)

- 用于 OpenGL 扩展加载
- 版本：2.1.0
- 安装命令：`pacman -S mingw-w64-x86_64-glew`
- 安装路径：`C:/msys64/mingw64/`

### 2.3 GLM (OpenGL Mathematics)

- 用于 3D 数学运算
- 版本：1.0.1
- 安装命令：`pacman -S mingw-w64-x86_64-glm`
- 安装路径：`C:/msys64/mingw64/`

## 3. 安装步骤

### 3.1 安装 MSYS2

1. 下载并安装 MSYS2：https://www.msys2.org/
2. 安装完成后，打开 "MSYS2 MinGW 64-bit" 终端（不是普通的 MSYS2 终端）

### 3.2 更新 MSYS2

```bash
pacman -Syu
```

### 3.3 安装依赖库

```bash
# 安装 SFML
pacman -S mingw-w64-x86_64-sfml

# 安装 GLEW
pacman -S mingw-w64-x86_64-glew

# 安装 GLM
pacman -S mingw-w64-x86_64-glm
```

### 3.4 验证安装

安装完成后，检查以下路径是否存在相应文件：

- `C:/msys64/mingw64/include/GL/glew.h`
- `C:/msys64/mingw64/include/glm/glm.hpp`
- `C:/msys64/mingw64/lib/libglew32.dll.a`

## 4. CMake 配置

### 4.1 编译器设置

```cmake
set(CMAKE_C_COMPILER "G:/mingw64/bin/gcc.exe")
set(CMAKE_CXX_COMPILER "G:/mingw64/bin/g++.exe")
```

### 4.2 库路径设置

```cmake
# SFML 路径
set(SFML_DIR "G:/SFML/SFML-2.6.2/lib/cmake/SFML")
set(SFML_ROOT "G:/SFML/SFML-2.6.2")

# GLEW 路径
set(GLEW_INCLUDE_DIRS "C:/msys64/mingw64/include")
set(GLEW_LIBRARIES "C:/msys64/mingw64/lib/libglew32.dll.a")

# GLM 路径
set(GLM_INCLUDE_DIRS "C:/msys64/mingw64/include")
```

### 4.3 包含目录设置

```cmake
include_directories(
    ${CMAKE_SOURCE_DIR}/include
    ${SFML_INCLUDE_DIRS}
    ${GLEW_INCLUDE_DIRS}
    ${GLM_INCLUDE_DIRS}
)
```

### 4.4 链接库设置

```cmake
target_link_libraries(RenderTest
    sfml-graphics
    sfml-window
    sfml-system
    ${GLEW_LIBRARIES}
    opengl32
)
```

## 5. 常见问题

### 5.1 找不到头文件

- 确保使用正确的 MSYS2 MinGW 64-bit 终端安装依赖
- 检查 `C:/msys64/mingw64/include/` 目录下是否存在相应头文件
- 确保 CMake 配置中的包含路径正确

### 5.2 链接错误

- 确保所有库都是 MinGW 版本
- 检查库文件路径是否正确
- 确保使用正确的链接顺序

### 5.3 运行时错误

- 确保所有 DLL 文件都在系统路径中或程序目录下
- 检查 OpenGL 上下文是否正确初始化
- 确保着色器文件路径正确

## 6. 注意事项

1. 必须使用 MSYS2 MinGW 64-bit 环境安装依赖，而不是普通的 MSYS2 环境
2. 所有依赖库必须使用 MinGW 版本，不能混用 MSVC 版本
3. 确保 CMake 配置中的路径与实际安装路径一致
4. 如果使用自定义的 SFML 路径，需要相应修改 CMake 配置

## 7. 参考资源

- MSYS2 官网：https://www.msys2.org/
- SFML 文档：https://www.sfml-dev.org/documentation.php
- GLEW 文档：http://glew.sourceforge.net/
- GLM 文档：https://github.com/g-truc/glm
