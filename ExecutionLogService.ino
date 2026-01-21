// #include <ESP8266WiFi.h>
// #include <ESP8266WebServer.h>
// #include <ArduinoJson.h>
// #include <FS.h>
// #include <NTPClient.h>
// #include <WiFiUdp.h>
// #include <TimeLib.h>
#include "common.h"  // 包含 common.h 文件


const int MAX_ACTIONS = 5;

void initialExecutionLog() {

  if (!SPIFFS.exists(ExecutionLogPath)) {

    File ExecuteLogfile = SPIFFS.open(ExecutionLogPath, "w");

    if (!ExecuteLogfile) {
      Serial.println("Failed to open file for writing");
      return;
    }

    // 初始化每日灑水器
    StaticJsonDocument<512> NewDoc;
    // timeClient.update();

    // NewDoc["PreviousCycle"] = "2024-06-28";  // 上個週期的日期

    NewDoc["PreviousCycle"] = getTodayDateWithoutTime();  // 上個週期的日期
    NewDoc["DailyCheck"] = getTodayDateWithoutTime();     // 每日例行檢查日期

    NewDoc.createNestedArray("MachineAction");
    serializeJson(NewDoc, ExecuteLogfile);
    ExecuteLogfile.close();

    // Serial.println("Initial Execution Log");
    // serializeJsonPretty(NewDoc, Serial);

  } else {
    Serial.println("Execution Log already exists.");
  }
}

void loadExecutionLog() {

  File ExecuteLogfile = SPIFFS.open(ExecutionLogPath, "r");

  if (!ExecuteLogfile) {
    Serial.println("無法讀取 灑水紀錄 ");
    return;
  }

  // ExecutionLog.clear();

  DeserializationError FileError = deserializeJson(ExecutionLog, ExecuteLogfile);

  if (FileError) {
    Serial.print("=== Deserialize Fail (machineWater Log) === ");
    Serial.println(FileError.c_str());
  } else {
    Serial.println("Load Execution Log");
    serializeJsonPretty(ExecutionLog, Serial);
  }

  ExecuteLogfile.close();

  //ExecutionLog["PreviousCycle"] = "2024-07-14";
  Serial.println("Load Execution Log");
  // serializeJsonPretty(ExecutionLog["PreviousCycle"], Serial);
  // serializeJsonPretty(ExecutionLog["DailyCheck"], Serial);
  serializeJsonPretty(ExecutionLog, Serial);
}

void addExecutionLog(String prefix) {


  File ExecuteLogfile = SPIFFS.open(ExecutionLogPath, "w");
 
  if (!ExecuteLogfile) {
    Serial.println("無法讀取 灑水紀錄 ");
    return;
  }

  JsonArray machineAction = ExecutionLog["MachineAction"].as<JsonArray>();

  if (!machineAction) {
    machineAction = ExecutionLog.createNestedArray("MachineAction");
  }

  machineAction.add(prefix + getTodayDateWithTime());

  // serializeJsonPretty(ExecutionLog, Serial);

  if (machineAction.size() > MAX_ACTIONS) {
    // 删除最旧的数据（最前面的数据）
    machineAction.remove(0);
  }

  serializeJson(ExecutionLog, ExecuteLogfile);
  ExecuteLogfile.close();
  // Serial.println("Add Execution Log");
}


void setPreviousCycleAsToday() {

  File ExecuteLogfile = SPIFFS.open(ExecutionLogPath, "w");

  if (!ExecuteLogfile) {
    Serial.println("無法讀取 灑水紀錄 ");
    return;
  }

  ExecutionLog["PreviousCycle"] = getTodayDateWithoutTime();  // 上個週期的日期
  serializeJson(ExecutionLog, ExecuteLogfile);
  ExecuteLogfile.close();
  loadExecutionLog();

  // ExecuteLogfile.seek(0);

  // DeserializationError FileError = deserializeJson(ExecutionLog, ExecuteLogfile);


  // ExecutionLog["PreviousCycle"] = getTodayDateWithoutTime();  // 上個週期的日期
  // serializeJsonPretty(ExecutionLog,Serial);
  // serializeJson(ExecutionLog, ExecuteLogfile);
  // ExecuteLogfile.close();
}




void setDailyCheckLogAsToday() {

  File ExecuteLogfile = SPIFFS.open(ExecutionLogPath, "w");

  if (!ExecuteLogfile) {
    Serial.println("無法讀取 灑水紀錄 ");
    return;
  }

  ExecutionLog["DailyCheck"] = getTodayDateWithoutTime();  // 上個週期的日期
  serializeJson(ExecutionLog, ExecuteLogfile);             // 將更新後的 ExecutionLog 寫入文件
  ExecuteLogfile.close();
  loadExecutionLog();

  // ExecuteLogfile.seek(0);

  // DeserializationError FileError = deserializeJson(ExecutionLog, ExecuteLogfile);

  // Serial.println("setDailyCheckAsToday");
  // serializeJsonPretty(ExecutionLog["DailyCheck"] , Serial);
  // Serial.println(getTodayDate());
  // ExecutionLog["DailyCheck"] = getTodayDateWithoutTime();  // 上個週期的日期
  // serializeJson(ExecutionLog, ExecuteLogfile);

  // ExecuteLogfile.close();

  // ExecuteLogfile = SPIFFS.open(ExecutionLogPath, "w");
  // if (!ExecuteLogfile) {
  //   Serial.println("無法寫入 灑水紀錄 ");
  //   return;
  // }

  // serializeJson(ExecutionLog, ExecuteLogfile);  // 將更新後的 ExecutionLog 寫入文件

  // ExecuteLogfile.close();
  // serializeJsonPretty(ExecutionLog, Serial);
}