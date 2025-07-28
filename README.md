# HID 游戏控制器/摇杆测试程序

这是一个使用 hidapi 库的 Windows C++ CMake 项目，用于处理来自游戏控制器和操纵杆的 HID 输入。

## 功能特性

1. **HID 设备枚举和过滤**
   - 扫描并列出系统中所有可用的 HID 设备
   - 过滤并突出显示具有游戏控制器/摇杆使用页面 ID 的设备
   - 提供已检测到的游戏控制器/摇杆列表，方便用户选择

2. **设备输入读取和显示**
   - 连接到用户选择的 HID 设备（飞行摇杆/摇杆）
   - 从所选设备持续读取输入数据
   - 解析并在 Windows 控制台中显示原始 HID 输入数据
   - 显示摇杆/控制器输入值（轴、按钮等）的实时更新

3. **支持的设备类型**
   - 游戏手柄 (Gamepad)
   - 摇杆 (Joystick)
   - 多轴控制器 (Multi-axis Controller)
   - 3D 游戏控制器
   - 弹球设备
   - 枪械设备

## 项目结构

```
HIDapi_Test/
├── CMakeLists.txt          # CMake 配置文件
├── CMakePresets.json       # CMake 预设配置
├── HIDapi_Test.cpp         # 主程序源文件
├── HIDapi_Test.h           # 头文件
├── include/                # hidapi 头文件目录
│   ├── hidapi.h
│   └── hidapi_winapi.h
├── x64/                    # hidapi Windows 库文件
│   ├── hidapi.dll
│   ├── hidapi.lib
│   └── hidapi.pdb
└── README.md               # 本文件
```

## 编译要求

- Windows 10/11
- Visual Studio 2019 或更新版本
- CMake 3.8 或更新版本
- C++20 支持

## 编译步骤

1. 克隆或下载项目到本地
2. 确保 `include/` 和 `x64/` 文件夹包含正确的 hidapi 文件
3. 使用 Visual Studio 打开项目文件夹或使用 CMake 命令行：

```bash
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

4. 编译完成后，`hidapi.dll` 会自动复制到输出目录

## 使用方法

1. 连接您的游戏控制器或摇杆到计算机
2. 运行编译后的 `HIDapi_Test.exe`
3. 程序会自动扫描并显示可用的游戏控制器设备
4. 从列表中选择要测试的设备（输入对应的序号）
5. 连接成功后，移动摇杆或按下按钮查看实时数据变化
6. 按任意键停止数据读取
7. 选择是否继续测试其他设备或退出程序

## 数据显示格式

程序会显示以下信息：
- **十六进制数据**: 原始 HID 报告的十六进制表示
- **十进制数据**: 原始 HID 报告的十进制表示
- **解析数据**: 尝试解析的轴和按钮信息
  - X轴、Y轴、Z轴、Rz轴的数值
  - 按下的按钮编号

## 支持的厂商

程序特别优化了对以下厂商设备的识别：
- Microsoft (Xbox 控制器)
- Sony (PlayStation 控制器)
- Nintendo (Switch Pro 控制器等)
- Logitech
- Razer
- Hori
- PowerA
- Mad Catz
- 以及其他符合 HID 标准的游戏控制器

## 故障排除

1. **找不到设备**: 确保游戏控制器已正确连接并被 Windows 识别
2. **无法连接设备**: 可能需要管理员权限运行程序
3. **中文显示异常**: 确保控制台支持 UTF-8 编码
4. **编译错误**: 检查 hidapi 库文件是否在正确位置

## 技术细节

- 使用 hidapi 库进行跨平台 HID 设备访问
- 支持非阻塞读取模式
- 实现了设备热插拔检测
- 包含详细的中文注释和错误处理
- 使用现代 C++20 特性

## 许可证

本项目使用的 hidapi 库遵循其原始许可证。项目代码可自由使用和修改。

## 贡献

欢迎提交 Issue 和 Pull Request 来改进这个项目。
