// HIDapi_Test.h: 标准系统包含文件的包含文件
// 或项目特定的包含文件。

#pragma once

// 标准 C++ 库
#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <thread>
#include <chrono>
#include <memory>
#include <map>
#include <sstream>

// Windows API 头文件
#ifdef _WIN32
#include <windows.h>
#include <setupapi.h>
#include <conio.h>  // 用于 _kbhit() 和 _getch()
#endif

// hidapi 库头文件
#include "hidapi.h"

// 使用标准命名空间
using namespace std;

// HID 设备信息结构体
struct HIDDeviceInfo {
    unsigned short vendor_id;      // 厂商 ID
    unsigned short product_id;     // 产品 ID
    wstring manufacturer_string;   // 制造商字符串
    wstring product_string;        // 产品字符串
    wstring serial_number;         // 序列号
    unsigned short usage_page;     // 使用页面
    unsigned short usage;          // 使用 ID
    string path;                   // 设备路径
    int interface_number;          // 接口号
    bool is_gamepad;              // 是否为游戏控制器
};

// 游戏控制器相关的 HID 使用页面和使用 ID 常量
namespace HIDUsage {
    // HID 使用页面
    const unsigned short USAGE_PAGE_GENERIC_DESKTOP = 0x01;
    const unsigned short USAGE_PAGE_GAME_CONTROLS = 0x05;
    const unsigned short USAGE_PAGE_BUTTON = 0x09;

    // 通用桌面使用 ID
    const unsigned short USAGE_JOYSTICK = 0x04;
    const unsigned short USAGE_GAMEPAD = 0x05;
    const unsigned short USAGE_MULTI_AXIS_CONTROLLER = 0x08;

    // 游戏控制使用 ID
    const unsigned short USAGE_3D_GAME_CONTROLLER = 0x20;
    const unsigned short USAGE_PINBALL_DEVICE = 0x21;
    const unsigned short USAGE_GUN_DEVICE = 0x22;
}

// 函数声明
vector<HIDDeviceInfo> enumerateHIDDevices();
vector<HIDDeviceInfo> filterGameControllers(const vector<HIDDeviceInfo>& devices);
void displayDeviceList(const vector<HIDDeviceInfo>& devices);
int selectDevice(const vector<HIDDeviceInfo>& devices);
bool connectAndReadDevice(const HIDDeviceInfo& device);
void displayRawData(const unsigned char* data, int length);
string wstringToString(const wstring& wstr);
void setConsoleUTF8();
void displayProgramInfo();
void displayHelp();
bool isValidGameController(const HIDDeviceInfo& device);
void clearScreen();
