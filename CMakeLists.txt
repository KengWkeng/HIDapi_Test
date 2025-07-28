# CMakeList.txt: HIDapi_Test 的 CMake 项目，在此处包括源代码并定义
# 项目特定的逻辑。
#
cmake_minimum_required (VERSION 3.8)

# 如果支持，请为 MSVC 编译器启用热重载。
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("HIDapi_Test")

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置 hidapi 库路径
set(HIDAPI_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include")
set(HIDAPI_LIBRARY_DIR "${CMAKE_CURRENT_SOURCE_DIR}/x64")

# 查找 hidapi 库文件
find_library(HIDAPI_LIBRARY
    NAMES hidapi
    PATHS ${HIDAPI_LIBRARY_DIR}
    NO_DEFAULT_PATH
)

# 检查是否找到 hidapi 库
if(NOT HIDAPI_LIBRARY)
    message(FATAL_ERROR "无法找到 hidapi 库文件在 ${HIDAPI_LIBRARY_DIR}")
endif()

# 将源代码添加到此项目的可执行文件。
add_executable (HIDapi_Test "HIDapi_Test.cpp" "HIDapi_Test.h")

# 添加包含目录
target_include_directories(HIDapi_Test PRIVATE ${HIDAPI_INCLUDE_DIR})

# 链接 hidapi 库
target_link_libraries(HIDapi_Test PRIVATE ${HIDAPI_LIBRARY})

# Windows 特定设置
if(WIN32)
    # 链接 Windows 系统库
    target_link_libraries(HIDapi_Test PRIVATE setupapi)

    # 设置控制台应用程序
    set_target_properties(HIDapi_Test PROPERTIES
        WIN32_EXECUTABLE FALSE
    )

    # 复制 hidapi.dll 到输出目录
    add_custom_command(TARGET HIDapi_Test POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${HIDAPI_LIBRARY_DIR}/hidapi.dll"
        $<TARGET_FILE_DIR:HIDapi_Test>
        COMMENT "复制 hidapi.dll 到输出目录"
    )
endif()

# 设置编译器特定选项
if(MSVC)
    # 启用 UTF-8 编码支持
    target_compile_options(HIDapi_Test PRIVATE /utf-8)
    # 禁用一些警告
    target_compile_options(HIDapi_Test PRIVATE /wd4996)
endif()
