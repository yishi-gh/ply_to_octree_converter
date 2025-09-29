cmake_minimum_required(VERSION 3.10)
project(ply_to_ot_converter)

# 查找 OctoMap 库（使用 find_package，但这只会设置变量）
find_package(octomap REQUIRED)

# 查找 PCL 库
find_package(PCL REQUIRED common io)

# 添加可执行文件
add_executable(ply_to_ot_converter ply_to_ot_converter.cpp)

# 链接所需的库：
# 1. PCL 库
# 2. OctoMap 库（使用传统变量链接方式）
target_link_libraries(ply_to_ot_converter
    ${PCL_LIBRARIES}           # PCL 库
    ${OCTOMAP_LIBRARIES}       # <--- 修正后的 OctoMap 链接方式
)