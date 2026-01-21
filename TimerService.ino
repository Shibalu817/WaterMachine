#include "common.h"  // 包含 common.h 文件

class TimeService {

  // 基本定時器結構
    struct Timer {
        char time_start[6];    //
        char time_stop[6];
        bool enabled;
    };

    // 循環定時器結構（繼承基本定時器）
    struct CycleTimer : public Timer {
        int cycle_days;  // 循環天數
    };



};

//檔案不存在時，初始化檔案 todayTimer.json
void initialTimer(const String& JsonFilePath, const String& TimerType = "") {

  if (!SPIFFS.exists(JsonFilePath)) {

    File file = SPIFFS.open(JsonFilePath, "w");

    if (!file) {
      Serial.println("Failed to open file for writing");
      return;
    }

    StaticJsonDocument<512> NewDoc;

    if (TimerType == "Cycle") {

      NewDoc["CycleDay"] = 1;
      for (int i = 0; i < 4; i++) {
        NewDoc["StartTime"][i] = "00:00";
        NewDoc["StopTime"][i] = "00:00";
        NewDoc["Enable"][i] = false;
      }
    } else {

      for (int i = 0; i < 4; i++) {
        NewDoc["StartTime"][i] = "00:00";
        NewDoc["StopTime"][i] = "00:00";
        NewDoc["Enable"][i] = false;
      }
    }

    serializeJson(NewDoc, file);
    file.close();

    // Serial.println("=====  Initial " + TimerType + " Timer =====");
  }
}

void loadCycleTimer() {

  File file = SPIFFS.open(CycleTimerFilePath, "r");

  if (!file) {
    Serial.println("無法讀取 每日灑水 資料");
    return;
  }
  CycleTimerData.clear();


  DeserializationError FileError = deserializeJson(CycleTimerData, file);

  if (FileError) {
    Serial.print("反序列化資料 (每日灑水) 失敗 ");
    Serial.println(FileError.c_str());
  }

  // serializeJsonPretty(CycleTimerData, Serial);
  file.close();
  // Serial.println("Load Cycle");
}

void loadTodayTimer() {

  cloneCycleTimerToDailyTimer();

  File file = SPIFFS.open(TodayTimerFilePath, "r");

  if (!file) {
    Serial.println("無法讀取 每日灑水 資料");
    return;
  }
  TodayTimerData.clear();

  DeserializationError FileError = deserializeJson(TodayTimerData, file);

  if (FileError) {
    Serial.print("反序列化資料 (每日灑水) 失敗 ");
    Serial.println(FileError.c_str());
  }

  // serializeJsonPretty(TodayTimerData,Serial);
  file.close();

  // Serial.println("Load Today");
}

void loadTimer() {

  loadCycleTimer();
  loadTodayTimer();
}

bool UpdateTimer(String data) {

  JsonDocument doc;
  DeserializationError error = deserializeJson(doc, data);

  const char* filePath = doc.containsKey("CycleDay") ? CycleTimerFilePath : TodayTimerFilePath;

  File file = SPIFFS.open(filePath, "w");

  if (!file) {
    Serial.println("Failed to open file for writing on handlePostRequest");
    file.close();
    return false;
  }

  if (error) {
    Serial.print("handlePostRequest deserializeJson() failed: ");
    Serial.println(error.c_str());
    // server.send(500, "text/plain", "JSON parsing failed");
    file.close();
    return false;
  }

  serializeJson(doc, file);
  file.close();
  // Serial.print("Timer Update");

  if (filePath == TodayTimerFilePath) {
    loadTodayTimer();  //Daily
  } else {
    loadCycleTimer();  //Cycle
  }
  return true;
}

void disableDailyTimer() {

  for (int i = 0; i < 4; i++) {
    TodayTimerData["Enable"][i] = false;
  }

  File file = SPIFFS.open(TodayTimerFilePath, "w");

  if (!file) {
    Serial.println("Failed to open file for writing");
    return;
  }

  serializeJson(TodayTimerData, file);
  file.close();
}


void OverNightUpdate() {

  if (ExecutionLog["DailyCheck"] != getTodayDateWithoutTime()) {

    if (timeClient.getHours() == 0 && timeClient.getMinutes() == 0) {

      Serial.println("==== OverNightUpdate ====");

      Serial.print(String(ExecutionLog["DailyCheck"]));
      Serial.print("->");

      disableDailyTimer();
      setDailyCheckLogAsToday();

      Serial.print(String(ExecutionLog["DailyCheck"]));



      // cloneCycleTimerToDailyTimer();
      // if (!cloneCycleTimerToDailyTimer()) {
      //   // Serial.println("==== Today don't need to update ====");

      // }






      loadTodayTimer();
    }
  }
}



bool cloneCycleTimerToDailyTimer() {

  //  Serial.println(String(ExecutionLog["PreviousCycle"]));
  int diffDay = daysBetween(ExecutionLog["PreviousCycle"], getTodayDateWithoutTime());
  Serial.println("");
  Serial.println("cloneCycleTimerToDailyTimer");

  Serial.print("PreviousCycle->");
  Serial.print(String(ExecutionLog["PreviousCycle"]));
  Serial.println("");
  Serial.print("diffDay->");
  Serial.println(String(diffDay));



  // Serial.println(String(CycleTimerData["CycleDay"]));

  int day = CycleTimerData["CycleDay"].as<int>();
  // Serial.println(String(day));

  // Serial.println(diffDay >= (CycleTimerData["CycleDay"].toInt()));

  // int day = (CycleTimerData["CycleDay"].toInt();


  if (diffDay >= CycleTimerData["CycleDay"].as<int>()) {

  Serial.println("Start To clone Cycle to Daily");
  File CycleTimerFile = SPIFFS.open(CycleTimerFilePath, "r");
  File TodayTimerFile = SPIFFS.open(TodayTimerFilePath, "w");

  if (!CycleTimerFile || !TodayTimerFile) {
    Serial.println("Failed to open file for writing");
    return false;
  }

  // if (!CycleTimerFile) {
  //   Serial.println("Failed to open file for writing");
  //   return false;
  // }

  StaticJsonDocument<512> clonedTimerData;

  deserializeJson(clonedTimerData, CycleTimerFile);

  // serializeJsonPretty(clonedTimerData, Serial);

  clonedTimerData.remove("CycleDay");

  Serial.print("[ clonedTimerData ]");
  serializeJsonPretty(clonedTimerData, Serial);
  Serial.println("");
  Serial.println("");
  Serial.println("");


  serializeJson(clonedTimerData, TodayTimerFile);

  CycleTimerFile.close();
  TodayTimerFile.close();

  Serial.println("==== setDailyCheckLogAsToday ====");

  Serial.print(String(ExecutionLog["PreviousCycle"]));
  Serial.print("->");

  // Serial.println(String(clonedTimerData));
  setPreviousCycleAsToday();
  Serial.print(String(ExecutionLog["PreviousCycle"]));

  return true;
  }

  return false;
}

bool IsCurrentTimeUp(const char* time) {

  char hourString[3];
  char minutesString[3];

  strncpy(hourString, time, 2);
  hourString[2] = '\0';

  strncpy(minutesString, time + 3, 2);
  minutesString[2] = '\0';

  int hour = atoi(hourString);
  int minutes = atoi(minutesString);

  String currentTime = getCurrentTime();
  String currentHour = currentTime.substring(0, 2);
  String currentMinutes = currentTime.substring(3, 5);
  // Serial.println("currentTime");
  // Serial.println(currentTime);
  // Serial.println("currentHour");
  // Serial.println(currentHour);
  // Serial.println("currentMinutes");
  // Serial.println(currentMinutes);

  //  Serial.println("atoi(currentHour)");
  // Serial.println(currentHour.toInt());
  //    Serial.println("atoi(currentMinutes)");
  //   Serial.println(atoi(currentMinutes));

  //  Serial.println("hour");
  //   Serial.println(hour);
  //    Serial.println("minutes");
  //   Serial.println(minutes);


  if (hour == currentHour.toInt() && minutes == currentMinutes.toInt()) {
    return true;
  }
  return false;
}
