#include "main.h"

// 显示页面枚举
enum DisplayPage {
  PAGE_STATUS = 0,
  PAGE_MIDI_MONITOR,
  PAGE_SETTINGS,
  PAGE_INFO,
  PAGE_COUNT
};

// 更新显示内容
void updateDisplay() {
  display.clearDisplay();
  
  switch (displayState.currentPage) {
    case PAGE_STATUS:
      drawStatusPage();
      break;
    case PAGE_MIDI_MONITOR:
      drawMidiMonitorPage();
      break;
    case PAGE_SETTINGS:
      drawSettingsPage();
      break;
    case PAGE_INFO:
      drawInfoPage();
      break;
  }
  
  display.display();
  
  // 减少MIDI活动指示
  if (displayState.midiActivity > 0) {
    displayState.midiActivity--;
  }
}

// 绘制状态页面
void drawStatusPage() {
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  // 标题
  display.setCursor(0, 0);
  display.println("=== MIDI控制器 ===");
  
  // 连接状态
  display.setCursor(0, 16);
  display.print("USB: ");
  display.println(displayState.usbDeviceCount > 0 ? "已连接" : "未连接");
  
  display.setCursor(0, 24);
  display.print("MIDI: ");
  display.println(displayState.midiConnected ? "已连接" : "未连接");
  
  // MIDI活动指示
  display.setCursor(0, 32);
  display.print("活动: ");
  if (displayState.midiActivity > 0) {
    display.println("●");
  } else {
    display.println("○");
  }
  
  // 最后消息（截断显示）
  display.setCursor(0, 40);
  display.println("最后消息:");
  display.setCursor(0, 48);
  String msg = displayState.lastMidiMessage;
  if (msg.length() > 16) {
    msg = msg.substring(0, 13) + "...";
  }
  display.println(msg);
}

// 绘制MIDI监控页面
void drawMidiMonitorPage() {
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  // 标题
  display.setCursor(0, 0);
  display.println("=== MIDI监控 ===");
  
  // 实时MIDI数据
  display.setCursor(0, 16);
  display.println("实时消息:");
  
  display.setCursor(0, 24);
  String msg = displayState.lastMidiMessage;
  if (msg.length() > 20) {
    display.println(msg.substring(0, 17) + "...");
  } else {
    display.println(msg);
  }
  
  // 活动指示器
  if (displayState.midiActivity > 0) {
    display.fillRect(0, 40, map(displayState.midiActivity, 0, 10, 0, 128), 8, SSD1306_WHITE);
  }
  
  // 时间戳
  display.setCursor(0, 56);
  display.println("T: " + String(millis() / 1000) + "s");
}

// 绘制设置页面
void drawSettingsPage() {
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  // 标题
  display.setCursor(0, 0);
  display.println("=== 设置 ===");
  
  // 设置选项
  display.setCursor(0, 16);
  display.println("1. MIDI通道");
  
  display.setCursor(0, 24);
  display.println("2. 时钟源");
  
  display.setCursor(0, 32);
  display.println("3. 转发模式");
  
  display.setCursor(0, 40);
  display.println("4. 显示亮度");
  
  display.setCursor(0, 48);
  display.println("5. 恢复出厂");
  
  // 选择指示器
  display.setCursor(120, 16 + (encoderValue % 5) * 8);
  display.println("<");
}

// 绘制信息页面
void drawInfoPage() {
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  // 标题
  display.setCursor(0, 0);
  display.println("=== 系统信息 ===");
  
  // 系统信息
  display.setCursor(0, 16);
  display.println("ESP32 S3");
  
  display.setCursor(0, 24);
  display.println("固件: v1.0.0");
  
  display.setCursor(0, 32);
  display.println("内存: " + String(ESP.getFreeHeap() / 1024) + "KB");
  
  display.setCursor(0, 40);
  display.println("运行: " + String(millis() / 1000) + "s");
  
  display.setCursor(0, 48);
  display.println("设备: " + String(displayState.usbDeviceCount));
}

// 显示菜单切换
void handleEncoder() {
  if (encoderValue != lastEncoderValue) {
    int diff = encoderValue - lastEncoderValue;
    
    if (displayState.menuActive) {
      // 在菜单内导航
      if (diff > 0) {
        // 下一个选项
      } else {
        // 上一个选项
      }
    } else {
      // 切换页面
      displayState.currentPage = (displayState.currentPage + diff + PAGE_COUNT) % PAGE_COUNT;
    }
    
    lastEncoderValue = encoderValue;
  }
  
  // 编码器按钮处理
  if (encoderButtonPressed) {
    encoderButtonPressed = false;
    displayState.menuActive = !displayState.menuActive;
    lastActivityTime = millis();
  }
}