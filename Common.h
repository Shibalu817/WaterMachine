#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ArduinoJson.h>
#include <FS.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <TimeLib.h>

#ifndef COMMON_H
#define COMMON_H


// const char* ssid = "ChengT";
// const char* password = "e1234567890";

const int waterValvePin = D5;  // 水閥
const int motorPin = D7;  // 馬達

const char* ssid = "26-12N-2.4G";
const char* password = "77888570";
//  const char* ssid = "H190-2F";
//  const char* password = "077888570";

ESP8266WebServer server(80);

// String machinestatus = "待命";

char machineStatus_new[10];

WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 28800, 60000);


unsigned long currentEpochTime;
unsigned long lastNtpMillis;
unsigned long lastMachineExecuteMillis;


const char* CssFilePath = "/styles.css";  // 週期灑水檔案路徑
const char* JsFilePath = "/script.js";  // 週期灑水檔案路徑


const char* ExecutionLogPath = "/ExecutionLog.json";  // 檔案路徑(灑水紀錄)
const char* TodayTimerFilePath = "/todayTimer.json";  // 今日灑水檔案路徑
const char* CycleTimerFilePath = "/cycleTimer.json";  // 週期灑水檔案路徑

StaticJsonDocument<512> ExecutionLog;
StaticJsonDocument<512> TodayTimerData;               // 今日灑水時間，每日 00:00 透過 cycleTimerData 更新，或 user 即時更新
StaticJsonDocument<512> CycleTimerData;               // 週期灑水時間，僅透過 user 更新


char currentMachineStartTime[6] = {0};
char currentMachineStopTime[6] = {0};

// String currentTimerExecteTime = "";
// String currentTimerStopTime = "";

#endif
