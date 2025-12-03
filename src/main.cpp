#include "main.h"

// 全局对象定义
Adafruit_SSD1306 display(OLED_WIDTH, OLED_HEIGHT, &Wire, -1);
MIDI_CREATE_INSTANCE(HardwareSerial, Serial2, MIDI);
USBHost usb;
MIDIUSBHost MIDIUSB(usb);

// 全局变量定义
int encoderValue = 0;
int lastEncoderValue = 0;
bool encoderButtonPressed = false;
bool clearSwitch1Pressed = false;
bool clearSwitch2Pressed = false;
unsigned long lastDisplayUpdate = 0;
unsigned long lastActivityTime = 0;

DisplayState displayState = {
  .currentPage = 0,
  .menuActive = false,
  .midiActivity = 0,
  .lastMidiMessage = "",
  .usbDeviceCount = 0,
  .midiConnected = false
};

// 中断服务函数
void IRAM_ATTR encoderISR() {
  static unsigned long lastInterruptTime = 0;
  unsigned long interruptTime = millis();
  
  if (interruptTime - lastInterruptTime > DEBOUNCE_DELAY) {
    bool clkState = digitalRead(ENCODER_CLK_PIN);
    bool dtState = digitalRead(ENCODER_DT_PIN);
    
    if (clkState != dtState) {
      encoderValue++;
    } else {
      encoderValue--;
    }
  }
  lastInterruptTime = interruptTime;
}

void IRAM_ATTR encoderButtonISR() {
  static unsigned long lastInterruptTime = 0;
  unsigned long interruptTime = millis();
  
  if (interruptTime - lastInterruptTime > DEBOUNCE_DELAY) {
    encoderButtonPressed = true;
  }
  lastInterruptTime = interruptTime;
}

void IRAM_ATTR clearSwitch1ISR() {
  clearSwitch1Pressed = true;
}

void IRAM_ATTR clearSwitch2ISR() {
  clearSwitch2Pressed = true;
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  
  Serial.println("ESP32 S3 MIDI Controller 启动中...");
  
  setupHardware();
  setupDisplay();
  setupMIDI();
  setupUSBHost();
  setupEncoder();
  
  Serial.println("系统初始化完成");
}

void setupHardware() {
  // 初始化GPIO
  pinMode(STATUS_LED_PIN, OUTPUT);
  digitalWrite(STATUS_LED_PIN, HIGH);
  
  pinMode(USB_HOST_POWER_PIN, OUTPUT);
  digitalWrite(USB_HOST_POWER_PIN, HIGH);
  
  pinMode(CLEAR_SWITCH_1_PIN, INPUT_PULLUP);
  pinMode(CLEAR_SWITCH_2_PIN, INPUT_PULLUP);
  
  Serial.println("硬件初始化完成");
}

void setupDisplay() {
  Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, OLED_I2C_ADDR)) {
    Serial.println("SSD1306 allocation failed");
    return;
  }
  
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println("MIDI Controller");
  display.println("ESP32 S3");
  display.display();
  
  Serial.println("OLED显示初始化完成");
}

void setupMIDI() {
  MIDI.begin(MIDI_CHANNEL_OMNI);
  MIDI.setHandleNoteOn(handleNoteOn);
  MIDI.setHandleNoteOff(handleNoteOff);
  MIDI.setHandleControlChange(handleControlChange);
  MIDI.setHandleProgramChange(handleProgramChange);
  
  Serial2.begin(31250, SERIAL_8N1, MIDI_RX_PIN, MIDI_TX_PIN);
  
  Serial.println("MIDI接口初始化完成");
}

void setupUSBHost() {
  usb.begin();
  MIDIUSB.begin();
  MIDIUSB.setHandleNoteOn(handleNoteOn);
  MIDIUSB.setHandleNoteOff(handleNoteOff);
  MIDIUSB.setHandleControlChange(handleControlChange);
  MIDIUSB.setHandleProgramChange(handleProgramChange);
  
  Serial.println("USB HOST初始化完成");
}

void setupEncoder() {
  pinMode(ENCODER_CLK_PIN, INPUT_PULLUP);
  pinMode(ENCODER_DT_PIN, INPUT_PULLUP);
  pinMode(ENCODER_SW_PIN, INPUT_PULLUP);
  
  attachInterrupt(digitalPinToInterrupt(ENCODER_CLK_PIN), encoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENCODER_SW_PIN), encoderButtonISR, FALLING);
  attachInterrupt(digitalPinToInterrupt(CLEAR_SWITCH_1_PIN), clearSwitch1ISR, FALLING);
  attachInterrupt(digitalPinToInterrupt(CLEAR_SWITCH_2_PIN), clearSwitch2ISR, FALLING);
  
  Serial.println("编码器和按键初始化完成");
}

void loop() {
  // 处理USB设备
  usb.Task();
  
  // 处理MIDI
  MIDI.read();
  MIDIUSB.read();
  
  // 处理用户输入
  handleEncoder();
  handleButtons();
  
  // 更新显示
  if (millis() - lastDisplayUpdate > DISPLAY_REFRESH_TIME) {
    updateDisplay();
    lastDisplayUpdate = millis();
  }
  
  // 状态LED闪烁
  static unsigned long lastLedToggle = 0;
  if (millis() - lastLedToggle > 1000) {
    digitalWrite(STATUS_LED_PIN, !digitalRead(STATUS_LED_PIN));
    lastLedToggle = millis();
  }
}