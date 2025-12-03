# ESP32 S3 MIDI控制器

基于ESP32 S3的MIDI控制器，支持USB HOST和MIDI 5针接口输入，配备OLED显示屏和EC11编码器。

## 硬件组件

- ESP32 S3开发板
- 0.96寸 OLED显示屏（SSD1306，I2C接口）
- EC11旋转编码器
- 2个清除开关（ tactile按钮）
- MIDI 5针DIN接口
- USB HOST接口（利用ESP32 S3原生USB OTG）

## 功能特性

- USB HOST功能：可连接USB MIDI设备
- MIDI 5针DIN接口输入：支持传统MIDI设备
- OLED显示：显示MIDI信息和系统状态
- EC11编码器：用于菜单导航和参数调节
- 清除开关：用于功能切换和确认操作

## 项目结构

```
├── src/
│   ├── main.cpp              # 主程序入口
│   ├── midi_handler.cpp       # MIDI处理模块
│   ├── usb_host.cpp          # USB HOST处理
│   ├── oled_display.cpp      # OLED显示控制
│   ├── encoder.cpp           # EC11编码器处理
│   └── config.h              # 配置文件
├── platformio.ini            # PlatformIO配置
├── README.md                 # 项目说明
└── docs/                     # 文档目录
    ├── hardware.md           # 硬件连接说明
    └── software.md           # 软件架构说明
```