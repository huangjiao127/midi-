#ifndef CONFIG_H
#define CONFIG_H

// 硬件引脚定义
// OLED显示屏 (I2C)
#define OLED_SDA_PIN 21
#define OLED_SCL_PIN 22
#define OLED_I2C_ADDR 0x3C
#define OLED_WIDTH 128
#define OLED_HEIGHT 64

// EC11编码器
#define ENCODER_CLK_PIN 4
#define ENCODER_DT_PIN 5
#define ENCODER_SW_PIN 6

// 清除开关
#define CLEAR_SWITCH_1_PIN 7
#define CLEAR_SWITCH_2_PIN 8

// MIDI 5针DIN接口 (UART)
#define MIDI_RX_PIN 16
#define MIDI_TX_PIN 17
#define MIDI_UART_NUM UART_NUM_2

// LED状态指示
#define STATUS_LED_PIN 2

// USB HOST配置
#define USB_HOST_POWER_PIN 10  // USB设备供电控制

// 系统配置
#define DEBOUNCE_DELAY 50      // 按键防抖延迟(ms)
#define ENCODER_STEPS 4        // 编码器步进值
#define DISPLAY_REFRESH_TIME 100  // 显示刷新间隔(ms)

// MIDI配置
#define MIDI_CHANNEL_OMNI 0    // 全通道监听
#define MIDI_BUFFER_SIZE 256    // MIDI缓冲区大小

// 菜单配置
#define MENU_TIMEOUT 10000      // 菜单超时时间(ms)
#define BRIGHTNESS_LEVELS 5     // 亮度等级数量

#endif // CONFIG_H