#include <iostream>
#include <string>
#include <pcl/io/ply_io.h>
#include <pcl/point_types.h>
#include <octomap/octomap.h>
#include <octomap/Pointcloud.h>

/**
 * @brief 将 PLY 文件转换为 OctoMap (.ot) 文件
 * * @param input_file 输入的 .ply 文件路径
 * @param output_file 输出的 .ot 文件路径
 * @param resolution OctoMap 的分辨率（体素边长，单位：米）
 * @param sensor_origin 插入点云时，传感器的位置（对于预处理地图通常是 (0,0,0)）
 * @return int 0 表示成功，-1 表示失败
 */
int convert(const std::string& input_file, const std::string& output_file, double resolution, const octomap::point3d& sensor_origin) {
    // 1. 加载 PLY 文件
    pcl::PointCloud<pcl::PointXYZ>::Ptr cloud(new pcl::PointCloud<pcl::PointXYZ>);
    if (pcl::io::loadPLYFile<pcl::PointXYZ>(input_file, *cloud) == -1) {
        std::cerr << "错误: 无法读取文件 " << input_file << std::endl;
        return -1;
    }

    std::cout << "成功加载文件: " << input_file << " (" << cloud->size() << " 个点)." << std::endl;

    // 2. 转换 PCL 点云到 OctoMap 格式
    octomap::Pointcloud octoCloud;
    for (const auto& point : cloud->points) {
        // 确保只包含有效的有限点
        if (std::isfinite(point.x) && std::isfinite(point.y) && std::isfinite(point.z)) {
            octoCloud.push_back(point.x, point.y, point.z);
        }
    }
    
    // 3. 创建并填充 OctoMap
    octomap::OcTree tree(resolution);
    
    // 插入点云。所有点被视为“占据”，点云周围的射线路径被视为“自由”。
    // 对于静态地图，sensor_origin (0,0,0) 即可。
    tree.insertPointCloud(octoCloud, sensor_origin);

    // 推荐步骤：修剪八叉树以减少内存和文件大小
    tree.prune(); 
    
    // 4. 保存为 .ot 二进制文件
    if (tree.writeBinary(output_file)) {
        std::cout << "---------------------------------------" << std::endl;
        std::cout << "成功保存 OctoMap 到 " << output_file << std::endl;
        std::cout << "八叉树分辨率: " << tree.getResolution() << " 米" << std::endl;
        return 0;
    } else {
        std::cerr << "错误: 无法将 OctoMap 写入文件 " << output_file << std::endl;
        return -1;
    }
}

int main(int argc, char** argv) {
    if (argc != 4) {
        std::cerr << "用法: " << argv[0] << " <输入.ply文件> <输出.ot文件> <分辨率_米>" << std::endl;
        std::cerr << "示例: " << argv[0] << " map.ply output.ot 0.1" << std::endl;
        return 1;
    }

    std::string input_file = argv[1];
    std::string output_file = argv[2];
    try {
        double resolution = std::stod(argv[3]);
        // 传感器原点通常设置为 (0,0,0)，因为点云已被假定为世界坐标系中的障碍物
        octomap::point3d sensor_origin(0.0f, 0.0f, 0.0f); 

        return convert(input_file, output_file, resolution, sensor_origin);
    } catch (const std::exception& e) {
        std::cerr << "错误: 分辨率参数无效。请确保输入一个数字。" << std::endl;
        return 1;
    }
}