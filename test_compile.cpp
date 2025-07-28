// 简单的编译测试文件
#include "HIDapi_Test.h"

int main() {
    // 测试 wstringToString 函数
    wstring test_wstr = L"测试中文字符串";
    string test_str = wstringToString(test_wstr);
    cout << "转换测试: " << test_str << endl;
    
    // 测试 HIDDeviceInfo 结构体
    HIDDeviceInfo device;
    device.vendor_id = 0x045E;
    device.product_id = 0x028E;
    device.manufacturer_string = L"Microsoft";
    device.product_string = L"Xbox Controller";
    device.is_gamepad = true;
    
    cout << "设备信息测试:" << endl;
    cout << "厂商: " << wstringToString(device.manufacturer_string) << endl;
    cout << "产品: " << wstringToString(device.product_string) << endl;
    cout << "是否为游戏手柄: " << (device.is_gamepad ? "是" : "否") << endl;
    
    return 0;
}
