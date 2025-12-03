#include "main.h"

// 编码器处理
void handleEncoder() {
  static int lastEncoderValue = 0;
  
  if (encoderValue != lastEncoderValue) {
    int diff = encoderValue - lastEncoderValue;
    
    // 根据当前页面处理编码器输入
    switch (displayState.currentPage) {
      case 0: // 状态页面
        // 在状态页面，编码器切换页面
        displayState.currentPage = (displayState.currentPage + diff + 4) % 4;
        break;
        
      case 1: // MIDI监控页面
        // 在监控页面，编码器可以调节显示内容
        break;
        
      case 2: // 设置页面
        // 在设置页面，编码器选择菜单项
        static int selectedSetting = 0;
        selectedSetting = (selectedSetting + diff + 5) % 5;
        break;
        
      case 3: // 信息页面
        // 在信息页面，编码器无特殊功能
        break;
    }
    
    lastEncoderValue = encoderValue;
    lastActivityTime = millis();
  }
  
  // 编码器按钮处理
  if (encoderButtonPressed) {
    encoderButtonPressed = false;
    handleEncoderButton();
  }
}

// 编码器按钮处理
void handleEncoderButton() {
  Serial.println("编码器按钮按下");
  
  switch (displayState.currentPage) {
    case 0: // 状态页面
      // 切换到下一个页面
      displayState.currentPage = (displayState.currentPage + 1) % 4;
      break;
      
    case 1: // MIDI监控页面
      // 清除MIDI消息历史
      displayState.lastMidiMessage = "已清除";
      break;
      
    case 2: // 设置页面
      // 进入选中的设置项
      enterSetting();
      break;
      
    case 3: // 信息页面
      // 返回状态页面
      displayState.currentPage = 0;
      break;
  }
  
  lastActivityTime = millis();
}

// 按键处理
void handleButtons() {
  // 清除开关1处理
  if (clearSwitch1Pressed) {
    clearSwitch1Pressed = false;
    handleClearSwitch1();
  }
  
  // 清除开关2处理
  if (clearSwitch2Pressed) {
    clearSwitch2Pressed = false;
    handleClearSwitch2();
  }
}

// 清除开关1处理
void handleClearSwitch1() {
  Serial.println("清除开关1按下");
  
  // 功能1：清除当前页面内容
  switch (displayState.currentPage) {
    case 1: // MIDI监控页面
      displayState.lastMidiMessage = "已清除监控数据";
      break;
      
    case 2: // 设置页面
      // 重置当前设置项
      displayState.lastMidiMessage = "设置已重置";
      break;
      
    default:
      // 其他页面清除最后消息
      displayState.lastMidiMessage = "";
      break;
  }
  
  lastActivityTime = millis();
}

// 清除开关2处理
void handleClearSwitch2() {
  Serial.println("清除开关2按下");
  
  // 功能2：特殊功能
  switch (displayState.currentPage) {
    case 0: // 状态页面
      // 刷新USB设备列表
      displayState.lastMidiMessage = "正在刷新设备列表...";
      break;
      
    case 1: // MIDI监控页面
      // 暂停/恢复监控
      static bool monitoringPaused = false;
      monitoringPaused = !monitoringPaused;
      displayState.lastMidiMessage = monitoringPaused ? "监控已暂停" : "监控已恢复";
      break;
      
    case 2: // 设置页面
      // 保存设置
      displayState.lastMidiMessage = "设置已保存";
      break;
      
    case 3: // 信息页面
      // 显示详细系统信息
      displayState.lastMidiMessage = "详细: " + String(ESP.getChipRevision());
      break;
  }
  
  lastActivityTime = millis();
}

// 进入设置项
void enterSetting() {
  static int selectedSetting = 0;
  
  switch (selectedSetting) {
    case 0: // MIDI通道设置
      displayState.lastMidiMessage = "MIDI通道设置";
      break;
      
    case 1: // 时钟源设置
      displayState.lastMidiMessage = "时钟源设置";
      break;
      
    case 2: // 转发模式设置
      displayState.lastMidiMessage = "转发模式设置";
      break;
      
    case 3: // 显示亮度设置
      adjustBrightness();
      break;
      
    case 4: // 恢复出厂设置
      displayState.lastMidiMessage = "恢复出厂设置";
      break;
  }
}

// 调节显示亮度
void adjustBrightness() {
  static int brightnessLevel = 1;
  brightnessLevel = (brightnessLevel + 1) % BRIGHTNESS_LEVELS;
  
  // 根据不同亮度等级设置OLED对比度
  uint8_t contrast = 0xFF;
  switch (brightnessLevel) {
    case 0: contrast = 0x00; break; // 关闭
    case 1: contrast = 0x40; break; // 低
    case 2: contrast = 0x80; break; // 中
    case 3: contrast = 0xC0; break; // 高
    case 4: contrast = 0xFF; break; // 最高
  }
  
  display.ssd1306_command(SSD1306_SETCONTRAST);
  display.ssd1306_command(contrast);
  
  displayState.lastMidiMessage = "亮度: " + String(brightnessLevel + 1) + "/5";
}

// 超时处理
void handleTimeout() {
  if (millis() - lastActivityTime > MENU_TIMEOUT) {
    // 超时返回状态页面
    displayState.currentPage = 0;
    displayState.menuActive = false;
    lastActivityTime = millis();
  }
}