// HIDapi_Test.cpp: 定义应用程序的入口点。
//

#include "HIDapi_Test.h"

// 清屏函数
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// 设置控制台为 UTF-8 编码以支持中文显示
void setConsoleUTF8() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    // 设置控制台字体以更好地显示中文
    CONSOLE_FONT_INFOEX cfi;
    cfi.cbSize = sizeof(cfi);
    cfi.nFont = 0;
    cfi.dwFontSize.X = 0;
    cfi.dwFontSize.Y = 16;
    cfi.FontFamily = FF_DONTCARE;
    cfi.FontWeight = FW_NORMAL;
    wcscpy_s(cfi.FaceName, L"Consolas");
    SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &cfi);
#endif
}

// 显示程序信息
void displayProgramInfo() {
    cout << "========================================" << endl;
    cout << "    HID 游戏控制器/摇杆测试程序" << endl;
    cout << "========================================" << endl;
    cout << "版本: 1.0" << endl;
    cout << "作者: HIDapi 测试程序" << endl;
    cout << "功能: 扫描、连接和读取 HID 游戏控制器数据" << endl;
    cout << "========================================" << endl;
    cout << "本程序将:" << endl;
    cout << "1. 扫描系统中的所有 HID 设备" << endl;
    cout << "2. 过滤出游戏控制器和摇杆设备" << endl;
    cout << "3. 允许您选择并连接到特定设备" << endl;
    cout << "4. 实时显示设备的输入数据" << endl;
    cout << "========================================" << endl << endl;
}

// 显示帮助信息
void displayHelp() {
    cout << "\n========== 使用帮助 ==========" << endl;
    cout << "1. 程序启动后会自动扫描 HID 设备" << endl;
    cout << "2. 从列表中选择要连接的游戏控制器" << endl;
    cout << "3. 连接成功后，移动摇杆或按下按钮查看数据变化" << endl;
    cout << "4. 在数据读取界面按任意键可停止读取" << endl;
    cout << "5. 输入 0 可退出设备选择" << endl;
    cout << "6. 支持的设备类型:" << endl;
    cout << "   - 游戏手柄 (Gamepad)" << endl;
    cout << "   - 摇杆 (Joystick)" << endl;
    cout << "   - 多轴控制器 (Multi-axis Controller)" << endl;
    cout << "   - 3D 游戏控制器" << endl;
    cout << "==============================" << endl;
}

// 更严格的游戏控制器验证
bool isValidGameController(const HIDDeviceInfo& device) {
    // 检查使用页面和使用 ID
    if (device.usage_page == HIDUsage::USAGE_PAGE_GENERIC_DESKTOP) {
        return (device.usage == HIDUsage::USAGE_JOYSTICK ||
                device.usage == HIDUsage::USAGE_GAMEPAD ||
                device.usage == HIDUsage::USAGE_MULTI_AXIS_CONTROLLER);
    } else if (device.usage_page == HIDUsage::USAGE_PAGE_GAME_CONTROLS) {
        return (device.usage == HIDUsage::USAGE_3D_GAME_CONTROLLER ||
                device.usage == HIDUsage::USAGE_PINBALL_DEVICE ||
                device.usage == HIDUsage::USAGE_GUN_DEVICE);
    }

    // 检查一些知名的游戏控制器厂商 ID
    vector<unsigned short> knownGamepadVendors = {
        0x045E, // Microsoft
        0x054C, // Sony
        0x057E, // Nintendo
        0x046D, // Logitech
        0x0E8F, // GreenAsia
        0x0079, // DragonRise
        0x1532, // Razer
        0x0F0D, // Hori
        0x20D6, // PowerA
        0x0738  // Mad Catz
    };

    for (auto vendorId : knownGamepadVendors) {
        if (device.vendor_id == vendorId) {
            return true;
        }
    }

    return false;
}

// 将宽字符串转换为普通字符串
string wstringToString(const wstring& wstr) {
    if (wstr.empty()) return string();

#ifdef _WIN32
    int size_needed = WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), NULL, 0, NULL, NULL);
    string strTo(size_needed, 0);
    WideCharToMultiByte(CP_UTF8, 0, &wstr[0], (int)wstr.size(), &strTo[0], size_needed, NULL, NULL);
    return strTo;
#else
    // 非 Windows 平台的简单转换
    return string(wstr.begin(), wstr.end());
#endif
}

// 枚举系统中所有的 HID 设备
vector<HIDDeviceInfo> enumerateHIDDevices() {
    vector<HIDDeviceInfo> devices;

    cout << "正在扫描系统中的 HID 设备..." << endl;

    // 获取 HID 设备枚举
    struct hid_device_info* devs = hid_enumerate(0x0, 0x0);
    struct hid_device_info* cur_dev = devs;

    int deviceCount = 0;
    while (cur_dev) {
        HIDDeviceInfo device;

        // 填充设备信息
        device.vendor_id = cur_dev->vendor_id;
        device.product_id = cur_dev->product_id;
        device.manufacturer_string = cur_dev->manufacturer_string ? cur_dev->manufacturer_string : L"未知制造商";
        device.product_string = cur_dev->product_string ? cur_dev->product_string : L"未知产品";
        device.serial_number = cur_dev->serial_number ? cur_dev->serial_number : L"无序列号";
        device.usage_page = cur_dev->usage_page;
        device.usage = cur_dev->usage;
        device.path = cur_dev->path ? cur_dev->path : "";
        device.interface_number = cur_dev->interface_number;

        // 判断是否为游戏控制器设备 - 使用更严格的验证
        device.is_gamepad = isValidGameController(device);

        devices.push_back(device);
        deviceCount++;
        cur_dev = cur_dev->next;
    }

    // 释放枚举资源
    hid_free_enumeration(devs);

    cout << "扫描完成，共发现 " << deviceCount << " 个 HID 设备。" << endl;
    return devices;
}

// 过滤出游戏控制器和摇杆设备
vector<HIDDeviceInfo> filterGameControllers(const vector<HIDDeviceInfo>& devices) {
    vector<HIDDeviceInfo> gameControllers;

    cout << "正在过滤游戏控制器和摇杆设备..." << endl;

    for (const auto& device : devices) {
        if (device.is_gamepad) {
            gameControllers.push_back(device);
        }
    }

    cout << "找到 " << gameControllers.size() << " 个游戏控制器/摇杆设备。" << endl;
    return gameControllers;
}

// 显示设备列表
void displayDeviceList(const vector<HIDDeviceInfo>& devices) {
    if (devices.empty()) {
        cout << "未发现任何游戏控制器或摇杆设备。" << endl;
        return;
    }

    cout << "\n========== 可用的游戏控制器/摇杆设备 ==========" << endl;
    cout << left << setw(4) << "序号"
         << setw(20) << "制造商"
         << setw(25) << "产品名称"
         << setw(12) << "厂商ID"
         << setw(12) << "产品ID"
         << setw(15) << "使用页面"
         << setw(10) << "使用ID" << endl;
    cout << string(98, '-') << endl;

    for (size_t i = 0; i < devices.size(); ++i) {
        const auto& device = devices[i];

        cout << left << setw(4) << (i + 1)
             << setw(20) << wstringToString(device.manufacturer_string).substr(0, 19)
             << setw(25) << wstringToString(device.product_string).substr(0, 24)
             << setw(12) << hex << "0x" << device.vendor_id << dec
             << setw(12) << hex << "0x" << device.product_id << dec
             << setw(15) << hex << "0x" << device.usage_page << dec
             << setw(10) << hex << "0x" << device.usage << dec << endl;
    }
    cout << string(98, '=') << endl;
}

// 用户选择设备
int selectDevice(const vector<HIDDeviceInfo>& devices) {
    if (devices.empty()) {
        return -1;
    }

    int choice;
    while (true) {
        cout << "\n请选择要连接的设备 (输入序号 1-" << devices.size() << ", 或输入 0 退出): ";
        cin >> choice;

        if (choice == 0) {
            cout << "用户选择退出程序。" << endl;
            return -1;
        }

        if (choice >= 1 && choice <= static_cast<int>(devices.size())) {
            return choice - 1; // 返回数组索引
        }

        cout << "无效的选择，请重新输入。" << endl;
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

// 显示原始 HID 数据
void displayRawData(const unsigned char* data, int length) {
    // 显示十六进制数据
    cout << "原始数据 (十六进制): ";
    for (int i = 0; i < length; ++i) {
        cout << hex << setfill('0') << setw(2) << static_cast<int>(data[i]) << " ";
    }
    cout << dec << endl;

    // 显示十进制数据
    cout << "原始数据 (十进制):   ";
    for (int i = 0; i < length; ++i) {
        cout << setfill(' ') << setw(3) << static_cast<int>(data[i]) << " ";
    }
    cout << endl;

    // 尝试解析常见的游戏控制器数据格式
    if (length >= 4) {
        cout << "解析数据: ";

        // 通常前几个字节是轴数据 (X, Y, Z, Rz 等)
        if (length >= 2) {
            cout << "X轴: " << setw(3) << static_cast<int>(data[0])
                 << " Y轴: " << setw(3) << static_cast<int>(data[1]);
        }

        if (length >= 4) {
            cout << " Z轴: " << setw(3) << static_cast<int>(data[2])
                 << " Rz轴: " << setw(3) << static_cast<int>(data[3]);
        }

        // 按钮数据通常在后面的字节中
        if (length >= 5) {
            cout << " 按钮: ";
            for (int i = 4; i < length && i < 8; ++i) {
                unsigned char buttons = data[i];
                for (int bit = 0; bit < 8; ++bit) {
                    if (buttons & (1 << bit)) {
                        cout << (i - 4) * 8 + bit + 1 << " ";
                    }
                }
            }
        }
        cout << endl;
    }

    cout << string(80, '-') << endl;
}

// 连接设备并读取输入数据
bool connectAndReadDevice(const HIDDeviceInfo& device) {
    cout << "\n正在连接到设备: " << wstringToString(device.product_string) << endl;
    cout << "制造商: " << wstringToString(device.manufacturer_string) << endl;
    cout << "厂商ID: 0x" << hex << device.vendor_id << ", 产品ID: 0x" << device.product_id << dec << endl;

    // 打开 HID 设备
    hid_device* handle = hid_open(device.vendor_id, device.product_id,
                                  device.serial_number.empty() ? NULL : device.serial_number.c_str());

    if (!handle) {
        cout << "错误: 无法打开设备。可能需要管理员权限或设备正在被其他程序使用。" << endl;
        return false;
    }

    cout << "设备连接成功！" << endl;

    // 设置非阻塞模式
    hid_set_nonblocking(handle, 1);

    // 获取设备信息
    wchar_t wstr[256];
    if (hid_get_manufacturer_string(handle, wstr, 256) == 0) {
        cout << "制造商字符串: " << wstringToString(wstring(wstr)) << endl;
    }

    if (hid_get_product_string(handle, wstr, 256) == 0) {
        cout << "产品字符串: " << wstringToString(wstring(wstr)) << endl;
    }

    if (hid_get_serial_number_string(handle, wstr, 256) == 0) {
        cout << "序列号: " << wstringToString(wstring(wstr)) << endl;
    }

    cout << "\n开始读取设备输入数据..." << endl;
    cout << "按任意键退出数据读取。" << endl;
    cout << string(80, '=') << endl;

    unsigned char buffer[256];
    int bytesRead;
    int readCount = 0;

    // 持续读取数据直到用户按键
    while (true) {
        // 检查是否有键盘输入
#ifdef _WIN32
        if (_kbhit()) {
            _getch(); // 消费按键
            break;
        }
#endif

        // 读取 HID 数据
        bytesRead = hid_read_timeout(handle, buffer, sizeof(buffer), 100); // 100ms 超时

        if (bytesRead > 0) {
            readCount++;
            cout << "读取 #" << readCount << " (长度: " << bytesRead << " 字节)" << endl;
            displayRawData(buffer, bytesRead);
        } else if (bytesRead < 0) {
            const wchar_t* error_msg = hid_error(handle);
            if (error_msg) {
                cout << "读取错误: " << wstringToString(wstring(error_msg)) << endl;
            } else {
                cout << "读取错误: 未知错误" << endl;
            }
            break;
        }

        // 短暂休眠以避免过度占用 CPU
        this_thread::sleep_for(chrono::milliseconds(10));
    }

    cout << "\n停止读取数据。" << endl;
    cout << "总共读取了 " << readCount << " 次数据。" << endl;

    // 关闭设备
    hid_close(handle);
    cout << "设备已断开连接。" << endl;

    return true;
}

// 主程序入口
int main() {
    // 设置控制台编码以支持中文
    setConsoleUTF8();

    // 显示程序信息
    displayProgramInfo();

    // 显示帮助信息
    cout << "是否需要查看使用帮助？(y/n): ";
    char helpChoice;
    cin >> helpChoice;
    if (helpChoice == 'y' || helpChoice == 'Y') {
        displayHelp();
        cout << "\n按任意键继续..." << endl;
#ifdef _WIN32
        _getch();
#endif
        clearScreen();
        displayProgramInfo();
    }

    // 初始化 hidapi 库
    if (hid_init() != 0) {
        cout << "错误: 无法初始化 hidapi 库。" << endl;
        cout << "请确保 hidapi.dll 文件在程序目录中。" << endl;
        cout << "按任意键退出..." << endl;
#ifdef _WIN32
        _getch();
#endif
        return -1;
    }

    cout << "hidapi 库初始化成功。" << endl << endl;

    try {
        // 主程序循环
        while (true) {
            // 1. 枚举所有 HID 设备
            vector<HIDDeviceInfo> allDevices = enumerateHIDDevices();

            if (allDevices.empty()) {
                cout << "系统中未发现任何 HID 设备。" << endl;
                break;
            }

            // 2. 过滤游戏控制器设备
            vector<HIDDeviceInfo> gameControllers = filterGameControllers(allDevices);

            if (gameControllers.empty()) {
                cout << "未发现任何游戏控制器或摇杆设备。" << endl;
                cout << "请确保您的游戏控制器已正确连接到计算机。" << endl;

                cout << "\n是否要查看所有 HID 设备列表？(y/n): ";
                char choice;
                cin >> choice;
                if (choice == 'y' || choice == 'Y') {
                    cout << "\n========== 所有 HID 设备列表 ==========" << endl;
                    displayDeviceList(allDevices);
                }
                break;
            }

            // 3. 显示游戏控制器列表
            displayDeviceList(gameControllers);

            // 4. 用户选择设备
            int selectedIndex = selectDevice(gameControllers);
            if (selectedIndex == -1) {
                break; // 用户选择退出
            }

            // 5. 连接并读取选定的设备
            const HIDDeviceInfo& selectedDevice = gameControllers[selectedIndex];
            cout << "\n您选择了设备: " << wstringToString(selectedDevice.product_string) << endl;

            bool success = connectAndReadDevice(selectedDevice);

            if (!success) {
                cout << "设备连接失败。" << endl;
            }

            // 6. 询问是否继续
            cout << "\n是否要重新扫描设备并继续？(y/n): ";
            char continueChoice;
            cin >> continueChoice;
            if (continueChoice != 'y' && continueChoice != 'Y') {
                break;
            }

            cout << "\n" << string(50, '=') << endl << endl;
        }
    }
    catch (const exception& e) {
        cout << "程序运行时发生异常: " << e.what() << endl;
    }
    catch (...) {
        cout << "程序运行时发生未知异常。" << endl;
    }

    // 清理 hidapi 库
    hid_exit();

    cout << "\n程序即将退出。感谢使用！" << endl;
    cout << "按任意键退出..." << endl;
#ifdef _WIN32
    _getch();
#endif

    return 0;
}
