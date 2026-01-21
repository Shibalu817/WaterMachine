// #include <dummy.h>

// #include <ESP8266WiFi.h>
// #include <ESP8266WebServer.h>
// #include <ArduinoJson.h>
// #include <FS.h>
// #include <NTPClient.h>
// // #include <WiFiUdp.h>
// #include <TimeLib.h>

#include "common.h"  // 包含 common.h 文件


// extern "C" {
// #include "user_interface.h"
// }

// const char* ssid = "26-12N-2.4G";
// const char* password = "77888570";


unsigned long previousEpochTime = 0;
const long interval = 10;  // 时间间隔（10秒）





extern const char htmlCss[] PROGMEM;
extern const char htmlJs[] PROGMEM;
extern const char htmlHead[] PROGMEM;

extern String generateDisplayTimerHTML(StaticJsonDocument<512> JsonDoc,
                                       const String& Prefix,
                                       const String& title);

extern String getDisplayDailyTimer();

// 顯示於網頁上的灑水器時間 (週期)
extern String getDisplayCycleTimer();

// 顯示於編輯灑水器頁面的灑水器時間

extern String generateEditPageHTML(StaticJsonDocument<512> JsonDoc,
                                   const String& Prefix,
                                   const String& title,
                                   const String& closeId,
                                   bool includeCycleDropdown = false);

extern String getEditDailyPage();

extern String getEditCyclePage();

extern String gethtmlContent();

extern void handleRoot();
extern void handleCssFile();
extern void handleJsFile();

extern void initialCssFile();
extern void initialJsFile();
extern void RunWebServer();

//檔案不存在時，初始化檔案 todayTimer.json
extern void initialTimer(const String& JsonFilePath, const String& TimerType);


extern void loadTimer();
extern void OverNightUpdate();



extern void initialExecutionLog();

extern void initialMachineAction();

extern bool UpdateTimer(String data);

void ConnectToWifi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
}

void initialSPIFFS() {


  if (!SPIFFS.begin()) {
    Serial.println("Failed to mount file system");
    return;
  }

  Dir dir = SPIFFS.openDir("/");

  Serial.println("格式化");
  while (dir.next()) {
    Serial.print("File: ");
    Serial.print(dir.fileName());
    Serial.print(" - Size: ");
    Serial.println(dir.fileSize());
  }

  SPIFFS.format();
  Serial.println("格式化完畢");
}


void setup() {

  Serial.begin(115200);

  pinMode(waterValvePin, OUTPUT);
  pinMode(motorPin, OUTPUT);

  // 初始化狀態
  digitalWrite(waterValvePin, HIGH);     // HIGH -> 220V 不接通 電磁閥 -> 水塔水閥開啟，灑水水閥關閉
  digitalWrite(motorPin, HIGH);          // HIGH -> 水塔控制馬達啟動
  
  

  
  // Serial.begin(115200);
  // pinMode(D7, OUTPUT);
  // digitalWrite(D7, HIGH);

  delay(1000);



  // 1. 連接 WiFi
  ConnectToWifi();

  Serial.println("");

  if (!SPIFFS.begin()) {
    Serial.println("Failed to mount file system");
    return;
  }


  // 2. 啟動時間伺服器
  timeClient.begin();

  if (timeClient.update()) {
    currentEpochTime = timeClient.getEpochTime();
    lastNtpMillis = millis();
  } else {
    Serial.println("NTP 更新失败");
  }


  //initialSPIFFS();

  initialExecutionLog();
  loadExecutionLog();
  initialCssFile();
  initialJsFile();


  server.on("/styles.css", HTTP_GET, handleCssFile);
  server.on("/script.js", HTTP_GET, handleJsFile);




  // 3. 檢查檔案是否需要初始化 (灑水紀錄、週期灑水、每日灑水)
  initialMachineAction();
  initialTimer(CycleTimerFilePath, "Cycle");
  initialTimer(TodayTimerFilePath, "Today");

  // 4. 載入檔案 (灑水紀錄、週期灑水、每日灑水)

  loadTimer();

  serializeJsonPretty(ExecutionLog, Serial);
  serializeJsonPretty(TodayTimerData, Serial);
  serializeJsonPretty(CycleTimerData, Serial);
  // 5.建立 web server
  RunWebServer();
}



void loop() {

  server.handleClient();

  // timeClient.update();


  GetCurrentTime();
  // unsigned long currentMillis = millis();  // 获取当前时间

  // Serial.println(currentEpochTime - previousEpochTime);
  if (currentEpochTime - previousEpochTime >= interval) {

    // Serial.println("10m past");
    previousEpochTime = currentEpochTime;  // 更新上一次时间

    OverNightUpdate();

    dailyMachineExecute();

    loadTodayTimer();
  }
}



void printMemoryUsage() {
  Serial.print("Free Heap: ");
  Serial.println(ESP.getFreeHeap());
}

void printClientStatus() {
  Serial.print("Number of clients: ");
  Serial.println(server.client().connected());
}


void handlePostRequest() {

  // Serial.println("Received a POST request");

  if (server.hasArg("plain")) {

    String message = server.arg("plain");
    // Serial.println("-- Receive post content--");
    // Serial.println(message);

    bool UpdateResult = UpdateTimer(message);

    if (UpdateResult) {
      server.send(200, "text/plain", "OK");
    } else {

      server.send(500, "text/plain", "JSON parsing failed");
    }

  } else {
    server.send(404, "text/plain", "POST data not found");
  }
}
