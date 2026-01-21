#include <cstring>

void initialMachineAction() {
  shutdownMachine();
  // strncpy(machineStatus, "待命", sizeof(machineStatus));
  // machineStatus[sizeof(machineStatus) - 1] = '\0';
  // digitalWrite(D7, LOW);
}

void startupMachine() {  // 強制啟動灑水器

  if (strcmp(machineStatus_new, "待機") == 0) {
    strncpy(machineStatus_new, "運轉中", sizeof(machineStatus_new));
    machineStatus_new[sizeof(machineStatus_new) - 1] = '\0';

    // if (isStringEmpty(currentMachineStopTime)){

    // }

    // 1. 賦予水閥高電位 (關閉水塔水閥，開啟灑水器水閥)
    // 3. 等待五秒
    // 2. 賦予馬達高電位 (啟動馬達) sprinklerValvePin
    digitalWrite(waterValvePin, LOW);  // HIGH -> 220V 接通水閥 -> 水塔水閥開啟，灑水水閥關閉
    digitalWrite(motorPin, LOW);       // HIGH -> 220V 接通馬達 -> 馬達強制停止
    // digitalWrite(waterValvePin, HIGH);  // HIGH -> 220V 接通水閥 -> 水塔水閥關閉，灑水水閥開啟
    // digitalWrite(motorPin, HIGH);       // HIGH -> 220V 接通馬達 -> 馬達強制啟動

    // digitalWrite(towerValvePin, LOW);
    // digitalWrite(sprinklerValvePin, LOW);
    addExecutionLog("啟動灑水 : ");
    getMachineStatus();
  }


  // if (machinestatus != "運轉中") {
  //   digitalWrite(D7, HIGH);
  //   machinestatus = "運轉中";
  //   // Serial.println("設定為" + machinestatus);
  //   addExecutionLog("啟動灑水 : ");
  //   getMachineStatus();
  // }
}

void shutdownMachine() {  // 強制中止灑水器

  if (strcmp(machineStatus_new, "待機") != 0) {
    strncpy(machineStatus_new, "待機", sizeof(machineStatus_new));
    machineStatus_new[sizeof(machineStatus_new) - 1] = '\0';
    digitalWrite(waterValvePin, HIGH);  // HIGH -> 220V 接通水閥 -> 水塔水閥關閉，灑水水閥開啟
    digitalWrite(motorPin, HIGH);       // HIGH -> 220V 接通馬達 -> 馬達強制啟動
    // digitalWrite(waterValvePin, LOW);  // HIGH -> 220V 接通水閥 -> 水塔水閥開啟，灑水水閥關閉
    // digitalWrite(motorPin, LOW);       // HIGH -> 220V 接通馬達 -> 馬達強制停止
    // digitalWrite(D7, HIGH);
    addExecutionLog("停止灑水 : ");
    getMachineStatus();
  }

  // if (machinestatus != "待機") {
  //   digitalWrite(D7, LOW);
  //   machinestatus = "待機";
  //   currentTimerStopTime = "";
  //   // Serial.println("設定為" + machinestatus);
  //   addExecutionLog("停止灑水 : ");
  //   getMachineStatus();
  // }
}

void getMachineStatus() {  // 取得灑水器狀態 (return Json fomat to client)

  JsonDocument Statusdoc;
  String json;

  if (strcmp(machineStatus_new, "運轉中") == 0) {
    Statusdoc["statusClass"] = "running";

  } else {
    Statusdoc["statusClass"] = "standby";
  }

  Statusdoc["statusText"] = machineStatus_new;



  serializeJson(Statusdoc, json);
  server.send(200, "application/json", json);
}


void dailyMachineExecute() {
  Serial.println("");
  Serial.print(" dailyMachineExecute ");
  Serial.print(GetCurrentTime());
  Serial.println("");
  // Serial.println(machinestatus);

  // Serial.println(machineStatus_new);
  Serial.println("[ TodayTimerData ]");
  serializeJsonPretty(TodayTimerData, Serial);
  Serial.println("");
  Serial.println("");
  Serial.println("");
  Serial.println("[ CycleTimerData ]");
  serializeJsonPretty(CycleTimerData, Serial);
  Serial.println("");
  Serial.println("");
  Serial.println("");
  Serial.println("[ ExecutionLog ]");
  serializeJsonPretty(ExecutionLog, Serial);

  if (strcmp(machineStatus_new, "待機") == 0) {

    for (int i = 0; i < 4; i++) {

      // Serial.println(TodayTimerData["Enable"][i] == true);
      // Serial.println(IsCurrentTimeUp(TodayTimerData["StartTime"][i]));
      if (TodayTimerData["Enable"][i] == true && IsCurrentTimeUp(TodayTimerData["StartTime"][i])) {

        Serial.println("IsCurrentTimeUp");


        strncpy(currentMachineStartTime, TodayTimerData["StartTime"][i], sizeof(currentMachineStartTime));
        currentMachineStartTime[sizeof(currentMachineStartTime) - 1] = '\0';  // 确保字符串以 null 结尾

        strncpy(currentMachineStopTime, TodayTimerData["StopTime"][i], sizeof(currentMachineStopTime));
        currentMachineStopTime[sizeof(currentMachineStopTime) - 1] = '\0';  // 确保字符串以 null 结尾

        startupMachine();

        // Serial.println(currentMachineStartTime);
        // Serial.println(currentMachineStopTime);
        // currentTimerExecteTime = TodayTimerData["StartTime"][i];
        // currentTimerStopTime = TodayTimerData["StopTime"][i];
      }
    }

  } else {

    if (IsCurrentTimeUp(currentMachineStopTime)) {
      memset(currentMachineStopTime, 0, sizeof(currentMachineStopTime));
      shutdownMachine();
    }
  }
  //  Serial.println(currentTimerExecteTime);
  //  Serial.println(currentTimerStopTime);
}

bool isStringEmpty(char* array) {
  return array[0] == '\0';
}