#include "main.h"

// MIDI回调函数
void handleNoteOn(byte channel, byte note, byte velocity) {
  displayState.midiActivity = 10;
  displayState.lastMidiMessage = "Note ON: Ch" + String(channel+1) + " N" + String(note) + " V" + String(velocity);
  lastActivityTime = millis();
  
  Serial.println(displayState.lastMidiMessage);
  
  // LED闪烁指示
  digitalWrite(STATUS_LED_PIN, HIGH);
  delay(10);
  digitalWrite(STATUS_LED_PIN, LOW);
}

void handleNoteOff(byte channel, byte note, byte velocity) {
  displayState.midiActivity = 5;
  displayState.lastMidiMessage = "Note OFF: Ch" + String(channel+1) + " N" + String(note);
  lastActivityTime = millis();
  
  Serial.println(displayState.lastMidiMessage);
}

void handleControlChange(byte channel, byte control, byte value) {
  displayState.midiActivity = 7;
  displayState.lastMidiMessage = "CC: Ch" + String(channel+1) + " #" + String(control) + " = " + String(value);
  lastActivityTime = millis();
  
  Serial.println(displayState.lastMidiMessage);
}

void handleProgramChange(byte channel, byte program) {
  displayState.midiActivity = 7;
  displayState.lastMidiMessage = "PC: Ch" + String(channel+1) + " -> " + String(program);
  lastActivityTime = millis();
  
  Serial.println(displayState.lastMidiMessage);
}

// MIDI处理函数
void handleMIDI() {
  // MIDI处理在主循环中通过read()函数完成
  // 这里可以添加额外的MIDI处理逻辑
  
  // 检查MIDI连接状态
  static unsigned long lastMidiCheck = 0;
  if (millis() - lastMidiCheck > 5000) {
    bool currentMidiState = (MIDI.read() || MIDIUSB.read());
    if (currentMidiState != displayState.midiConnected) {
      displayState.midiConnected = currentMidiState;
      Serial.println("MIDI连接状态: " + String(displayState.midiConnected ? "已连接" : "未连接"));
    }
    lastMidiCheck = millis();
  }
}

// MIDI消息转发（可选功能）
void forwardMIDIMessage(byte type, byte channel, byte data1, byte data2) {
  // 将接收到的MIDI消息转发到其他接口
  // 例如：从USB MIDI转发到DIN MIDI，或反之
  
  switch(type) {
    case midi::NoteOn:
      MIDI.sendNoteOn(data1, data2, channel);
      MIDIUSB.sendNoteOn(data1, data2, channel);
      break;
      
    case midi::NoteOff:
      MIDI.sendNoteOff(data1, data2, channel);
      MIDIUSB.sendNoteOff(data1, data2, channel);
      break;
      
    case midi::ControlChange:
      MIDI.sendControlChange(data1, data2, channel);
      MIDIUSB.sendControlChange(data1, data2, channel);
      break;
      
    case midi::ProgramChange:
      MIDI.sendProgramChange(data1, channel);
      MIDIUSB.sendProgramChange(data1, channel);
      break;
  }
}