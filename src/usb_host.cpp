#include "main.h"

// USB HOST处理函数
void setupUSBHost() {
  // 初始化USB HOST
  if (!usb.Init()) {
    Serial.println("USB HOST初始化失败");
    return;
  }
  
  Serial.println("USB HOST初始化成功");
}

void handleUSBHost() {
  // USB任务处理（在主循环中调用）
  usb.Task();
  
  // 检查USB设备连接状态
  static unsigned long lastUsbCheck = 0;
  if (millis() - lastUsbCheck > 2000) {
    checkUSBDevices();
    lastUsbCheck = millis();
  }
}

void checkUSBDevices() {
  // 检查连接的USB设备数量
  uint8_t deviceCount = usb.getDeviceCount();
  
  if (deviceCount != displayState.usbDeviceCount) {
    displayState.usbDeviceCount = deviceCount;
    Serial.println("USB设备数量: " + String(deviceCount));
    
    for (uint8_t i = 0; i < deviceCount; i++) {
      USBDevice* device = usb.getDevice(i);
      if (device) {
        Serial.println("设备 " + String(i) + ": " + String(device->idVendor(), HEX) + ":" + String(device->idProduct(), HEX));
      }
    }
  }
}

// USB MIDI设备检测
bool isUSBMIDIDevice(USBDevice* device) {
  if (!device) return false;
  
  // 检查设备是否为MIDI类设备
  return (device->bDeviceClass == 0x01 && device->bDeviceSubClass == 0x03);
}

// USB设备枚举回调
void onDeviceConnected(USBDevice* device) {
  if (device) {
    Serial.println("USB设备连接: " + String(device->idVendor(), HEX) + ":" + String(device->idProduct(), HEX));
    
    if (isUSBMIDIDevice(device)) {
      Serial.println("检测到USB MIDI设备");
      displayState.midiConnected = true;
    }
  }
}

void onDeviceDisconnected(USBDevice* device) {
  if (device) {
    Serial.println("USB设备断开: " + String(device->idVendor(), HEX) + ":" + String(device->idProduct(), HEX));
    
    if (isUSBMIDIDevice(device)) {
      Serial.println("USB MIDI设备断开");
      displayState.midiConnected = false;
    }
  }
}