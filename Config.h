#ifndef COMMON_H
#define COMMON_H

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ArduinoJson.h>
#include <FS.h>
#include <NTPClient.h>
#include <WiFiUdp.h>
#include <TimeLib.h>

// 配置相關常數
struct Config {
    // WiFi 設定
    static constexpr const char* WIFI_SSID = "ChengT";
    static constexpr const char* WIFI_PASSWORD = "e1234567890";
    
    // PIN 腳位設定
    static constexpr uint8_t WATER_VALVE_PIN = D5;
    static constexpr uint8_t MOTOR_PIN = D7;
    
    // 檔案路徑
    static constexpr const char* CSS_FILE_PATH = "/styles.css";
    static constexpr const char* JS_FILE_PATH = "/script.js";
    static constexpr const char* EXECUTION_LOG_PATH = "/ExecutionLog.json";
    static constexpr const char* TODAY_TIMER_PATH = "/todayTimer.json";
    static constexpr const char* CYCLE_TIMER_PATH = "/cycleTimer.json";
    
    // NTP 設定
    static constexpr const char* NTP_SERVER = "pool.ntp.org";
    static constexpr long UTC_OFFSET = 28800;  // UTC+8
    static constexpr unsigned long NTP_UPDATE_INTERVAL = 60000;  // 1分鐘更新一次
};

// 系統狀態列舉
enum class SystemStatus {
    STANDBY,
    WATERING,
    ERROR,
    MAINTENANCE
};

// 系統狀態管理類
class StatusManager {
public:
    static const char* toString(SystemStatus status) {
        switch(status) {
            case SystemStatus::STANDBY: return "待命";
            case SystemStatus::WATERING: return "澆水中";
            case SystemStatus::ERROR: return "錯誤";
            case SystemStatus::MAINTENANCE: return "維護中";
            default: return "未知";
        }
    }
    
    static SystemStatus fromString(const char* status) {
        if(strcmp(status, "待命") == 0) return SystemStatus::STANDBY;
        if(strcmp(status, "澆水中") == 0) return SystemStatus::WATERING;
        if(strcmp(status, "錯誤") == 0) return SystemStatus::ERROR;
        if(strcmp(status, "維護中") == 0) return SystemStatus::MAINTENANCE;
        return SystemStatus::STANDBY;
    }
};

// 時間管理類
class TimeManager {
public:
    static bool isValidTimeFormat(const char* timeStr) {
        if(strlen(timeStr) != 5) return false;
        return (timeStr[2] == ':' &&
                isdigit(timeStr[0]) && isdigit(timeStr[1]) &&
                isdigit(timeStr[3]) && isdigit(timeStr[4]));
    }
};

// 全局變數
extern ESP8266WebServer server;
extern WiFiUDP ntpUDP;
extern NTPClient timeClient;

// JSON 文檔
extern StaticJsonDocument<512> ExecutionLog;
extern StaticJsonDocument<512> TodayTimerData;
extern StaticJsonDocument<512> CycleTimerData;

// 系統時間變數
extern unsigned long currentEpochTime;
extern unsigned long lastNtpMillis;
extern unsigned long lastMachineExecuteMillis;

// 機器執行時間
extern char currentMachineStartTime[6];
extern char currentMachineStopTime[6];

// 當前系統狀態
extern SystemStatus currentStatus;

#endif // COMMON_H