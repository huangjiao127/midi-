# 添加必要的函数声明到main.h

#ifndef MAIN_H
#define MAIN_H

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <MIDI.h>
#include <USBHost.h>
#include "config.h"

// 前向声明
void handleNoteOn(byte channel, byte note, byte velocity);
void handleNoteOff(byte channel, byte note, byte velocity);
void handleControlChange(byte channel, byte control, byte value);
void handleProgramChange(byte channel, byte program);

void handleEncoder();
void handleEncoderButton();
void handleButtons();
void handleClearSwitch1();
void handleClearSwitch2();
void enterSetting();
void adjustBrightness();
void handleTimeout();

void updateDisplay();
void drawStatusPage();
void drawMidiMonitorPage();
void drawSettingsPage();
void drawInfoPage();

void setupUSBHost();
void handleUSBHost();
void checkUSBDevices();
bool isUSBMIDIDevice(USBDevice* device);
void onDeviceConnected(USBDevice* device);
void onDeviceDisconnected(USBDevice* device);

void handleMIDI();
void forwardMIDIMessage(byte type, byte channel, byte data1, byte data2);

#endif // MAIN_H