String getTodayDateWithoutTime() {

  // timeClient.update();

  // String formattedDate = timeClient.getFormattedDate();  // 取得今天日期與時間 xxxx-xx-xxTHH:MM:SS
  String formattedDate = GetCurrentTime();  // 取得今天日期與時間 xxxx-xx-xxTHH:MM

  int splitT = formattedDate.indexOf("T");
  String dateWithoutTime = formattedDate.substring(0, splitT);  // "xxxx-xx-xx HH:MM"
  // Serial.println("getTodayDateWithoutTime");
  // Serial.println(dateWithoutTime);
  return dateWithoutTime;
}



String getTodayDateWithTime() {

  //timeClient.update();

  // String formattedDate = timeClient.getFormattedDate();  // 取得今天日期與時間 xxxx-xx-xxTHH:MM:SS
  String formattedDate = GetCurrentTime();  // 取得今天日期與時間 xxxx-xx-xxTHH:MM

  int splitT = formattedDate.indexOf("T");
  String dateWithoutSeconds = formattedDate.substring(0, splitT) + " " + formattedDate.substring(splitT + 1, splitT + 6);  // "xxxx-xx-xx HH:MM"

  // Serial.println("getTodayDateWithTime");
  // Serial.println(dateWithoutSeconds);

  return dateWithoutSeconds;
}


String getCurrentTime() {

  //timeClient.update();

  // String formattedDate = timeClient.getFormattedDate();  // 取得今天日期與時間 xxxx-xx-xxTHH:MM:SS
  String formattedDate = GetCurrentTime();  // 取得今天日期與時間 xxxx-xx-xxTHH:MM

  int splitT = formattedDate.indexOf("T");
  String time = formattedDate.substring(splitT + 1, splitT + 6);  // "xxxx-xx-xx HH:MM"

  // Serial.println("getCurrentTime");
  // Serial.println(time);

  return time;
}



int daysBetween(String oldStampStr, String latestStampStr) {

  const char* oldDayStamp = oldStampStr.c_str();
  const char* latestDayStamp = latestStampStr.c_str();

  // 解析日期字串
  int year1, month1, day1;
  int year2, month2, day2;

  sscanf(oldDayStamp, "%d-%d-%d", &year1, &month1, &day1);
  sscanf(latestDayStamp, "%d-%d-%d", &year2, &month2, &day2);

  // 將日期轉換為 tm 結構
  struct tm tm1 = { 0 };
  struct tm tm2 = { 0 };

  tm1.tm_year = year1 - 1900;  // tm_year 是從 1900 年開始的年數
  tm1.tm_mon = month1 - 1;     // tm_mon 是從 0 到 11
  tm1.tm_mday = day1;

  tm2.tm_year = year2 - 1900;
  tm2.tm_mon = month2 - 1;
  tm2.tm_mday = day2;

  // 將 tm 結構轉換為時間戳
  time_t time1 = mktime(&tm1);
  time_t time2 = mktime(&tm2);



  Serial.println("oldStampStr");
  Serial.println(oldStampStr);
  Serial.println("oldStampStr");
  Serial.println(latestStampStr);

  // 計算兩個時間戳之間的秒數差異並轉換為天數
  double difference = difftime(time2, time1);

  Serial.println("difference");
  Serial.println(difference);
  int days = difference / 86400;  // 每天 86400 秒

  return days;
}

String formatTime(unsigned long epochTime) {
  time_t rawTime = epochTime;
  struct tm* timeInfo = gmtime(&rawTime);

  char buffer[20];
  strftime(buffer, sizeof(buffer), "%Y-%m-%dT%H:%M", timeInfo);

  return String(buffer);
}

String GetCurrentTime() {

  if (WiFi.status() == WL_CONNECTED && timeClient.update()) {
    currentEpochTime = timeClient.getEpochTime();
    lastNtpMillis = millis();
    // Serial.println("Time updated from NTP");
  } else {
    unsigned long currentMillis = millis();
    unsigned long elapsedMillis = currentMillis - lastNtpMillis;

    // Serial.print("currentMillis: ");
    // Serial.println(currentMillis);
    // Serial.print("lastNtpMillis: ");
    // Serial.println(lastNtpMillis);
    // Serial.print("elapsedMillis: ");
    // Serial.println(elapsedMillis);

    if (elapsedMillis >= 1000) {                 // 只有当 elapsedMillis >= 1000 时才更新 currentEpochTime
      currentEpochTime += elapsedMillis / 1000;  // Update epoch time in seconds
      lastNtpMillis = currentMillis;             // Update the last known millis time
      // Serial.print("Updated currentEpochTime: ");
      // Serial.println(currentEpochTime);
      // Serial.println("Time updated from internal clock");
    }
    // Serial.println("Time updated from internal clock");
  }

  return formatTime(currentEpochTime);
}
