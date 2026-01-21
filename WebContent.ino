// #include <Arduino.h>
// #include <ESP8266WiFi.h>
// #include <ESP8266WebServer.h>
// #include <ArduinoJson.h>
// #include <FS.h>
// #include <NTPClient.h>
// #include <WiFiUdp.h>
// #include <TimeLib.h>
// #include <Arduino.h>
#include "common.h"  // 包含 common.h 文件


// const char htmlCss[] PROGMEM = R"rawliteral(
//   <style>button {margin: 0 5px;border: none;border-radius: 4px;font-weight: bold;text-align: center;letter-spacing: 1px;}button[name="startup_btn"] {border: none;background-color: #16a085;color: #ffffff;}button[name="shutdown_btn"] {color: #16a085;border: 1px solid #16a085;background-color: #ffffff;}button[name="editTimer_Btn"] {margin-left: auto;background-color: #0067B8; color: #FFFFFF;}button[name="saveChange_Btn"] {background-color: #0067B8;color: #FFFFFF;}button[name="undoChange_Btn"] {color: #0067B8;border: 1px solid #0067B8;background-color: #ffffff;}.machineStatus-row {display: flex;flex-direction: row;font-size: 14px;font-weight: 900;margin-top: auto;color: #081C28;}#machineStatus-circle {width: 15px;height: 15px;border-radius: 50%;background-color: red; margin-left: 5px; margin-Top:2px;animation: blink 1s infinite;}@keyframes blink {0% {opacity: 0;}50% {opacity: 1;}100% {opacity: 0;}}#machineStatus-circle.running {background-color: red;animation: blink 1s infinite;animation-delay: 0.5s;}#machineStatus-circle.standby {background-color: green;animation: none;}#machineStatus-circle.disconnected {display: none;}.machineStatus-button-container {display: flex;flex-direction: row;justify-content: flex-end;margin: 15px auto 10px auto;}.displyTimer-title-row {display: flex;}.displayTime-text {margin: 8px 0;font-size: 16px;font-family: Arial;font-weight: bold;}.displyTimer-title {font-size: 18px;color: #e67e22;font-weight: 900;margin-top: auto;}.hiddenTime-text{display: none;}.modal {display: none; position: fixed; z-index: 1; left: 0;top: 0;width: 100%; height: 100%; overflow: auto; background-color: rgb(0,0,0); background-color: rgba(0,0,0,0.4); /* 透明度 */}.modal-content {background-color: #fefefe;margin: 5% auto; padding: 20px;border: 1px solid #888;width: 80%; }.edit-PageTitle {display: flex;flex-direction: row;align-content: flex-start;margin: 5px 0 12px 0;border-bottom: 1px solid #ddd;}.editTimer-text {font-size: 125%;margin: auto 0;color: #16a085;font-weight: 900;}.close {color: #aaa;float: right;font-size: 30px;margin-left: auto;line-height: 1;}.close:hover,.close:focus {color: black;text-decoration: none;cursor: pointer;}.timeDisplay {padding: 5px;margin: 5px 0;}.switch {position: relative;display: inline-block;width: 40px;height: 20px;margin-left: 16px;margin-top: auto;}.switch input {opacity: 0;width: 0;height: 0;}.slider {position: absolute;cursor: pointer;top: 0;left: 0;right: 0;bottom: 0;background-color: #ccc;-webkit-transition: .4s;transition: .4s;}.slider:before {position: absolute;content: "";height: 15px;width: 15px;left: 4px;bottom: 2px;background-color: white;-webkit-transition: .4s;transition: .4s;}input:checked + .slider {background-color: #2196F3;}input:focus + .slider {box-shadow: 0 0 1px #2196F3;}input:checked + .slider:before {-webkit-transform: translateX(18px);-ms-transform: translateX(18px);transform: translateX(18px);} .slider.round {border-radius: 34px;}.slider.round:before {border-radius: 50%;}.timeInput {margin-top: 12px;font-size: 28px;}.edit-GroupBlock {margin: 5px 0 5px 0;}.edit-timerGroupTitle-row {display: flex;flex-direction: row;margin: 8px 0;}.edit-GroupNumber {margin-top: auto;}.timeSetCotent {margin: 8px 0 0 0;font-weight: 500;}.editTimerButton-Row {  display: flex;  flex-direction: row;  justify-content: flex-end;   }.editTimerButtoninvalid {background-color: red;}.custom-dropdown {position: relative;display: inline-block;}.custom-dropdown select {border: 2px solid #0067B8;background-color: white;color: #0067B8;font-size: inherit;padding-right: 25px;margin: 0;border-radius: 3px;text-indent: 0.01px;text-overflow: '';-webkit-appearance: button; margin: 0 5px;}.custom-dropdown::before,.custom-dropdown::after {content: "";position: absolute;pointer-events: none;} </style>
// )rawliteral";





const char htmlJs[] PROGMEM = R"rawliteral(
  <script>
        var dailyModal = document.getElementById("DailyModal");        
        var dailybtn = document.getElementById("editDailyBtn");
        var dailyspan = document.getElementById("close1");
        var cycleModal = document.getElementById("CycleModal");
        var cycleBtn = document.getElementById("editCycleBtn");
        var cyclespan = document.getElementById("close2");       
        document.getElementById('editCycleDay-select').value = @displayCycleDay@;

       dailybtn.onclick = function () {
          dailyModal.style.display = "block";
        }

        cycleBtn.onclick = function () {
            cycleModal.style.display = "block";
        }

        dailyspan.onclick = cancelAllEdits;

        cyclespan.onclick = cancelAllEdits;

        windows.cancelAllEdits = function cancelAllEdits() {
            dailyModal.style.display = "none";
            cycleModal.style.display = "none";           
        }

        function updateMachineStatus(url, confirmMessage) {
            var response = confirm(confirmMessage);
            if (response) {
                var xhr = new XMLHttpRequest();
                xhr.onreadystatechange = function () {
                    if (this.readyState == 4 && this.status == 200) {
                        var response = JSON.parse(this.responseText);
                        var statusTextElement = document.getElementById("machineStatus-text");
                        var statusCircleElement = document.getElementById("machineStatus-circle");

                        statusTextElement.innerHTML = response.statusText;

                        statusCircleElement.className = ''; 
                        statusCircleElement.classList.add(response.statusClass);      
                    }
                };
                xhr.open("GET", url, true);
                xhr.send();
            }
        }

        function startUpMachine() {
            updateMachineStatus("/startupMachine", "確定要 '強制啟動' 灑水器嗎?");
        }

        function shutdownMachine() {
            updateMachineStatus("/shutdownMachine", "確定要 '強制停止' 灑水器嗎?");
        }

          // 儲存編輯後的每日灑水時間      

         function saveTimerChanges(type) {

           var Allvalid = true;
           var StartTime_Array = [];
           var EndTimes_Array = [];
           var Enabled_array = [];

           for (var i = 1; i <= 4; i++) {
              // console.log(i);
               var startTime = document.getElementById(`edit${type}StartTimer${i}`);
               var endTime = document.getElementById(`edit${type}EndTimer${i}`);  
               var isEnabled = document.getElementById(`editEnabled${type}Timer${i}`);
              // console.log(startTime);
              // console.log(endTime);
              // console.log(isEnabled.checked);

              startTime.classList.remove('editTimerButtoninvalid');
              endTime.classList.remove('editTimerButtoninvalid');

               StartTime_Array.push(startTime.value);
               EndTimes_Array.push(endTime.value);
               Enabled_array.push(isEnabled.checked);

               if (isEnabled.checked) {

                   var valid = false;

                   if (startTime.value != '' && endTime.value != '') {

                       var start = new Date('1970-01-01T' + startTime.value + 'Z');
                       var end = new Date('1970-01-01T' + endTime.value + 'Z');

                       var diff = (end - start) / 60000;

                       if (diff >= 10 && diff <= 120) {
                           valid = true;
                       }

                   }
                   if (!valid) {
                        startTime.classList.add('editTimerButtoninvalid');
                        endTime.classList.add('editTimerButtoninvalid');
                   }
                   Allvalid = Allvalid && valid;
               }
           }
           if (!Allvalid) {
               alert('請確認每組被啟用的時間符合規範 \n\n 1.時間欄位不能為空 \n 2. 起始時間不能大於結束時間 \n 3. 每組灑水時間不能少於10分鐘，不能超過120分鐘');
               return;
           }

           var xhr = new XMLHttpRequest();
           xhr.open("POST", "/post", true);
           xhr.setRequestHeader("Content-Type", "application/json");
           xhr.onreadystatechange = function () {


               if (xhr.readyState === XMLHttpRequest.DONE) {  // 请求完成
                   if (xhr.status === 200) {
                       console.log("Response from server: ", xhr.responseText);
                       alert( (type=="Daily" ? "今日" : "週期") + "灑水時間已成功更新 !!");
                        setTimeout(() => {window.location.reload();}, 300);
                      
                       
                   } else {
                       console.log("Failed to post data. Server responded with status: " + xhr.status);
                       alert("灑水時間更新失敗，請再重試一次");
                   }
               }
           };       

          var data;
          if (type === 'Daily') {
                data = JSON.stringify({
                  StartTime: StartTime_Array,
                  StopTime: EndTimes_Array,
                  Enable: Enabled_array
                  });
          } 
          else{
            var cycleDay = document.getElementById('editCycleDay-select').value;
            data = JSON.stringify({
                  CycleDay: cycleDay,
                  StartTime: StartTime_Array,
                  StopTime: EndTimes_Array,
                  Enable: Enabled_array
                  });
          }

          console.log(data);
            xhr.send(data);
       }
      </script>
)rawliteral";

// <script type="text/javascript" src="/script.js"></script>

const char htmlHead[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="zh-TW">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1"> <!-- 添加視口元標籤 -->
    <link rel="stylesheet" type="text/css" href="/styles.css">
    <script type="text/javascript" src="/script.js"></script>
    
</head>
<body>
    <div>
        <div class="machineStatus-row">
            <span>灑水器狀態：</span>
            <span id="machineStatus-text">@status@</span>
            <div id="machineStatus-circle" class="@statusClass@"></div>
        </div>    
        <div class="machineStatus-button-container">
            <button onclick="startUpMachine()" name="startup_btn">強制啟動</button>
            <button onclick="shutdownMachine()" name="shutdown_btn">強制停止</button>
        </div>
    </div>
    <hr />
)rawliteral";


String generateDisplayTimerHTML(StaticJsonDocument<512> JsonDoc,
                                const String& Prefix,
                                const String& title) {

  String displayTimer = "";

  // JsonDoc["StartTime"], CycleTimerData["StopTime"], CycleTimerData["Enable"]

  for (size_t i = 0; i < JsonDoc["StartTime"].size(); i++) {
    const char* startTime = JsonDoc["StartTime"][i];
    const char* stopTime = JsonDoc["StopTime"][i];
    String enable = JsonDoc["Enable"][i];

    displayTimer += "<li ";
    displayTimer += enable == "true" ? R"rawliteral(class="displayTime-text")rawliteral" : R"rawliteral(class="hiddenTime-text")rawliteral";
    displayTimer += ">" + String(startTime) + " - " + String(stopTime) + "</li>";
  }

  String html = R"rawliteral(
    <div class=")rawliteral"
                + Prefix + R"rawliteral(TimerBlock">
      <div class="displyTimer-title-row">
        <span class="displyTimer-title">)rawliteral"
                + title + R"rawliteral(</span>
        <button id="edit)rawliteral"
                + Prefix + R"rawliteral(Btn" name="editTimer_Btn">編輯</button>
      </div>
      <ul>)rawliteral"
                + displayTimer + R"rawliteral(</ul>
    </div>
    <hr />
  )rawliteral";

  return html;
}


String generateMachineExecutionLogHTML() {

  String html = "";

  // serializeJsonPretty(ExecutionLog["MachineAction"], Serial);

  int index = ExecutionLog["MachineAction"].size();

  // Serial.println(String(ExecutionLog["MachineAction"].size()));
  if (index > 0) {

    String log = "";
    int exportedLogRow =0;
    while (index) {      
      exportedLogRow++;
      const char* logtime = ExecutionLog["MachineAction"][index - 1];


      log += "<li>" + String(logtime) + "</li>";
      index--;
      if(exportedLogRow>=4){
        break;
      }
    }

    html += R"rawliteral(
    <div><ul>)rawliteral"
                  + log + R"rawliteral(</ul>
    </div>
    <hr />
  )rawliteral";
    // Serial.println(html);
  }
  return html;
}

// 顯示於網頁上的灑水器時間 (每日)
String getDisplayDailyTimer() {
  return generateDisplayTimerHTML(TodayTimerData, "Daily", "今日灑水時間");
}

// 顯示於網頁上的灑水器時間 (週期)
String getDisplayCycleTimer() {
  String additionalInfo = R"rawliteral(每&nbsp;<u style="color: green; font-weight:600;">&nbsp;&nbsp;<span id="displayCycleDay-Text">@displayCycleDay@</span>&nbsp;天&nbsp;&nbsp; </u> 循環灑水一次)rawliteral";
  return generateDisplayTimerHTML(CycleTimerData, "Cycle", additionalInfo);
}


String getEditDailyPage() {
  return generateEditPageHTML(TodayTimerData, "Daily", "編輯今日灑水時間", "close1");
}

String getEditCyclePage() {
  return generateEditPageHTML(CycleTimerData, "Cycle", "編輯循環灑水時間", "close2", true);
}


String generateEditPageHTML(StaticJsonDocument<512> JsonDoc,
                            const String& Prefix,
                            const String& title,
                            const String& closeId,
                            bool includeCycleDropdown) {

  String displayTimer = "";

  for (size_t i = 0; i < JsonDoc["StartTime"].size(); i++) {
    const char* startTime = JsonDoc["StartTime"][i];
    const char* stopTime = JsonDoc["StopTime"][i];
    String enable = JsonDoc["Enable"][i];
    String enableStatus = (enable == "true") ? " checked" : "";

    displayTimer += R"rawliteral(
      <div class="edit-GroupBlock">
        <div class="edit-timerGroupTitle-row">
          <span class="edit-GroupNumber">第 )rawliteral"
                    + String(i + 1) + R"rawliteral( 組 </span>
          <label class="switch">
            <input type="checkbox" id="editEnabled)rawliteral"
                    + Prefix + R"rawliteral(Timer)rawliteral" + String(i + 1) + R"rawliteral(")rawliteral" + enableStatus + R"rawliteral( />
            <span class="slider round"></span>
          </label>
        </div>
        <div class="edit-timer">
          <div>
            開始時間 <input type="time" id="edit)rawliteral"
                    + Prefix + R"rawliteral(StartTimer)rawliteral" + String(i + 1) + R"rawliteral(" value=")rawliteral" + String(startTime) + R"rawliteral(" />
          </div>
          <div class="timeSetCotent">
            結束時間 <input type="time" id="edit)rawliteral"
                    + Prefix + R"rawliteral(EndTimer)rawliteral" + String(i + 1) + R"rawliteral(" value=")rawliteral" + String(stopTime) + R"rawliteral(" />
          </div>
        </div>
      </div>
      <hr />)rawliteral";
  }

  String cycleDropdown = "";
  if (includeCycleDropdown) {
    cycleDropdown = R"rawliteral(
      <div class="edit-GroupBlock">
        <span class="custom-dropdown">
          每
          <select id="editCycleDay-select">
            <option value="1">1</option>
            <option value="2">2</option>
            <option value="3">3</option>
            <option value="4">4</option>
            <option value="5">5</option>
            <option value="6">6</option>
            <option value="7">7</option>
          </select> 天重複一次，執行下列四個時段的灑水任務
        </span>
      </div>
      <hr />)rawliteral";
  }

  String html = R"rawliteral(
    <div id=")rawliteral"
                + Prefix + R"rawliteral(Modal" class="modal">
      <div class="modal-content">
        <div class="edit-PageTitle">
          <h2 class="editTimer-text">)rawliteral"
                + title + R"rawliteral(</h2>
          <span id=")rawliteral"
                + closeId + R"rawliteral(" class="close">&times;</span>
        </div>)rawliteral"
                + cycleDropdown + displayTimer + R"rawliteral(
        <div class="editTimerButton-Row">
          <button onclick="saveTimerChanges(')rawliteral"
                + Prefix + R"rawliteral(')" name="saveChange_Btn">儲存</button>
          <button onclick="cancelAllEdits()" name="undoChange_Btn">取消</button>
        </div>
      </div>
    </div>)rawliteral";

  return html;
}



// 組裝 html 畫面
String gethtmlContent() {

  String html = String(htmlHead);
  // html.replace("@CSS@", String(htmlCss));
  html += getDisplayDailyTimer();
  html += getDisplayCycleTimer();
  html += generateMachineExecutionLogHTML();
  html += getEditDailyPage();
  html += getEditCyclePage();
  // html += String(htmlJs);
  html.replace("@displayCycleDay@", String(CycleTimerData["CycleDay"]));
  html += "</body></html>";
  html.replace("@status@", machineStatus_new);
  html.replace("@statusClass@", strcmp(machineStatus_new, "待機") == 0 ? "standby" : "running");

  // Serial.println(getDisplayDailyTimer());
  // Serial.println(getDisplayCycleTimer());
  // Serial.println(getEditDailyPage());
  // Serial.println(getEditCyclePage());
  return html;
}

void handleRoot() {

  // String htmlResponse = gethtmlContent();  // 將標籤 @status@ 替換為 machinestatus 的值

  // Serial.println(gethtmlContent());
  //  size_t fileSize = file.size();
  // server.setContentLength(fileSize);
  // server.sendHeader("Content-Type", "text/html");
  // server.sendHeader("Connection", "close");
  server.send(200, "text/html; charset=utf-8", gethtmlContent());
}


void initialCssFile() {

  if (!SPIFFS.exists(CssFilePath)) {

    File file = SPIFFS.open(CssFilePath, "w");

    if (!file) {
      Serial.println("Failed to open file for writing");
      return;
    }

    const char* cssContent = R"rawliteral(
   button {} button[name="startup_btn"] {border: none;background-color: #16a085;color: #ffffff;}button[name="shutdown_btn"] {color: #16a085;border: 1px solid #16a085;background-color: #ffffff;}button[name="editTimer_Btn"] {margin-left: auto;background-color: #0067B8; color: #FFFFFF;}button[name="saveChange_Btn"] {background-color: #0067B8;color: #FFFFFF;}button[name="undoChange_Btn"] {color: #0067B8;border: 1px solid #0067B8;background-color: #ffffff;}button {margin: 0 5px;border: none;border-radius: 4px;font-weight: bold;text-align: center;letter-spacing: 1px;}.machineStatus-row {display: flex;flex-direction: row;font-size: 14px;font-weight: 900;margin-top: auto;color: #081C28;}#machineStatus-circle {width: 15px;height: 15px;border-radius: 50%;background-color: red; margin-left: 5px; margin-Top:2px;animation: blink 1s infinite;}@keyframes blink {0% {opacity: 0;}50% {opacity: 1;}100% {opacity: 0;}}#machineStatus-circle.running {background-color: red;animation: blink 1s infinite;animation-delay: 0.5s;}#machineStatus-circle.standby {background-color: green;animation: none;}#machineStatus-circle.disconnected {display: none;}.machineStatus-button-container {display: flex;flex-direction: row;justify-content: flex-end;margin: 15px auto 10px auto;}.displyTimer-title-row {display: flex;}.displayTime-text {margin: 8px 0;font-size: 16px;font-family: Arial;font-weight: bold;}.displyTimer-title {font-size: 18px;color: #e67e22;font-weight: 900;margin-top: auto;}.hiddenTime-text{display: none;}.modal {display: none; position: fixed; z-index: 1; left: 0;top: 0;width: 100%; height: 100%; overflow: auto; background-color: rgb(0,0,0); background-color: rgba(0,0,0,0.4); /* 透明度 */}.modal-content {background-color: #fefefe;margin: 5% auto; padding: 20px;border: 1px solid #888;width: 80%; }.edit-PageTitle {display: flex;flex-direction: row;align-content: flex-start;margin: 5px 0 12px 0;border-bottom: 1px solid #ddd;}.editTimer-text {font-size: 125%;margin: auto 0;color: #16a085;font-weight: 900;}.close {color: #aaa;float: right;font-size: 30px;margin-left: auto;line-height: 1;}.close:hover,.close:focus {color: black;text-decoration: none;cursor: pointer;}.timeDisplay {padding: 5px;margin: 5px 0;}.switch {position: relative;display: inline-block;width: 40px;height: 20px;margin-left: 16px;margin-top: auto;}.switch input {opacity: 0;width: 0;height: 0;}.slider {position: absolute;cursor: pointer;top: 0;left: 0;right: 0;bottom: 0;background-color: #ccc;-webkit-transition: .4s;transition: .4s;}.slider:before {position: absolute;content: "";height: 15px;width: 15px;left: 4px;bottom: 2px;background-color: white;-webkit-transition: .4s;transition: .4s;}input:checked + .slider {background-color: #2196F3;}input:focus + .slider {box-shadow: 0 0 1px #2196F3;}input:checked + .slider:before {-webkit-transform: translateX(18px);-ms-transform: translateX(18px);transform: translateX(18px);} .slider.round {border-radius: 34px;}.slider.round:before {border-radius: 50%;}.timeInput {margin-top: 12px;font-size: 28px;}.edit-GroupBlock {margin: 5px 0 5px 0;}.edit-timerGroupTitle-row {display: flex;flex-direction: row;margin: 8px 0;}.edit-GroupNumber {margin-top: auto;}.timeSetCotent {margin: 8px 0 0 0;font-weight: 500;}.editTimerButton-Row {  display: flex;  flex-direction: row;  justify-content: flex-end;   }.editTimerButtoninvalid {background-color: red;}.custom-dropdown {position: relative;display: inline-block;}.custom-dropdown select {border: 2px solid #0067B8;background-color: white;color: #0067B8;font-size: inherit;padding-right: 25px;margin: 0;border-radius: 3px;text-indent: 0.01px;text-overflow: '';-webkit-appearance: button; margin: 0 5px;}.custom-dropdown::before,.custom-dropdown::after {content: "";position: absolute;pointer-events: none;}
)rawliteral";


    file.print(cssContent);
    file.close();
  }
}


void initialJsFile() {

  if (!SPIFFS.exists(JsFilePath)) {

    File Jsfile = SPIFFS.open(JsFilePath, "w");

    if (!Jsfile) {
      Serial.println("Failed to open file for writing");
      return;
    }

    const char* JsContent = R"rawliteral(
document.addEventListener('DOMContentLoaded',function() {
	 var dailyModal = document.getElementById("DailyModal");        
        var dailybtn = document.getElementById("editDailyBtn");
        var dailyspan = document.getElementById("close1");
        var cycleModal = document.getElementById("CycleModal");
        var cycleBtn = document.getElementById("editCycleBtn");
        var cyclespan = document.getElementById("close2");       
        document.getElementById('editCycleDay-select').value = @displayCycleDay@;

       dailybtn.onclick = function () {
          dailyModal.style.display = "block";
        }

        cycleBtn.onclick = function () {
            cycleModal.style.display = "block";
        }

        window.cancelAllEdits= function cancelAllEdits() {
            dailyModal.style.display = "none";
            cycleModal.style.display = "none";           
        }
        dailyspan.onclick = cancelAllEdits;

        cyclespan.onclick = cancelAllEdits;

        

        window.updateMachineStatus= function updateMachineStatus(url, confirmMessage) {
            var response = confirm(confirmMessage);
            if (response) {
                var xhr = new XMLHttpRequest();
                xhr.onreadystatechange = function () {
                    if (this.readyState == 4 && this.status == 200) {
                        var response = JSON.parse(this.responseText);
                        var statusTextElement = document.getElementById("machineStatus-text");
                        var statusCircleElement = document.getElementById("machineStatus-circle");

                        statusTextElement.innerHTML = response.statusText;

                        statusCircleElement.className = ''; 
                        statusCircleElement.classList.add(response.statusClass);      
                    }
                };
                xhr.open("GET", url, true);
                xhr.send();
            }
        }

        window.startUpMachine = function startUpMachine() {
            updateMachineStatus("/startupMachine", "確定要 '強制啟動' 灑水器嗎?");
        }

         window.shutdownMachine = function shutdownMachine() {
            updateMachineStatus("/shutdownMachine", "確定要 '強制停止' 灑水器嗎?");
        }

          // 儲存編輯後的每日灑水時間      

         window.saveTimerChanges = function saveTimerChanges(type) {

           var Allvalid = true;
           var StartTime_Array = [];
           var EndTimes_Array = [];
           var Enabled_array = [];

           for (var i = 1; i <= 4; i++) {
              // console.log(i);
               var startTime = document.getElementById(`edit${type}StartTimer${i}`);
               var endTime = document.getElementById(`edit${type}EndTimer${i}`);  
               var isEnabled = document.getElementById(`editEnabled${type}Timer${i}`);
              // console.log(startTime);
              // console.log(endTime);
              // console.log(isEnabled.checked);

              startTime.classList.remove('editTimerButtoninvalid');
              endTime.classList.remove('editTimerButtoninvalid');

               StartTime_Array.push(startTime.value);
               EndTimes_Array.push(endTime.value);
               Enabled_array.push(isEnabled.checked);

               if (isEnabled.checked) {

                   var valid = false;

                   if (startTime.value != '' && endTime.value != '') {

                       var start = new Date('1970-01-01T' + startTime.value + 'Z');
                       var end = new Date('1970-01-01T' + endTime.value + 'Z');

                       var diff = (end - start) / 60000;

                       if (diff >= 10 && diff <= 120) {
                           valid = true;
                       }

                   }
                   if (!valid) {
                        startTime.classList.add('editTimerButtoninvalid');
                        endTime.classList.add('editTimerButtoninvalid');
                   }
                   Allvalid = Allvalid && valid;
               }
           }
           if (!Allvalid) {
               alert('請確認每組被啟用的時間符合規範 \n\n 1.時間欄位不能為空 \n 2. 起始時間不能大於結束時間 \n 3. 每組灑水時間不能少於10分鐘，不能超過120分鐘');
               return;
           }

           var xhr = new XMLHttpRequest();
           xhr.open("POST", "/post", true);
           xhr.setRequestHeader("Content-Type", "application/json");
           xhr.onreadystatechange = function () {


               if (xhr.readyState === XMLHttpRequest.DONE) {  // 请求完成
                   if (xhr.status === 200) {
                       console.log("Response from server: ", xhr.responseText);
                       alert( (type=="Daily" ? "今日" : "週期") + "灑水時間已成功更新 !!");
                        setTimeout(() => {window.location.reload();}, 300);
                      
                       
                   } else {
                       console.log("Failed to post data. Server responded with status: " + xhr.status);
                       alert("灑水時間更新失敗，請再重試一次");
                   }
               }
           };       

          var data;
          if (type === 'Daily') {
                data = JSON.stringify({
                  StartTime: StartTime_Array,
                  StopTime: EndTimes_Array,
                  Enable: Enabled_array
                  });
          } 
          else{
            var cycleDay = document.getElementById('editCycleDay-select').value;
            data = JSON.stringify({
                  CycleDay: cycleDay,
                  StartTime: StartTime_Array,
                  StopTime: EndTimes_Array,
                  Enable: Enabled_array
                  });
          }

          console.log(data);
            xhr.send(data);
       }}
)
)rawliteral";


    Jsfile.print(JsContent);
    Jsfile.close();
  }
}

void handleCssFile() {
  if (!SPIFFS.exists(CssFilePath)) {
    Serial.println("CSS file not found");
    server.send(404, "text/plain", "File Not Found");
    return;
  }

  File file = SPIFFS.open(CssFilePath, "r");
  if (!file) {
    server.send(500, "text/plain", "File Open Failed");
    return;
  }

  server.streamFile(file, "text/css");
  file.close();
}

void handleJsFile() {

  if (!SPIFFS.exists(JsFilePath)) {
    Serial.println("Js file not found");
    server.send(404, "text/plain", "File Not Found");
    return;
  }

  File file = SPIFFS.open(JsFilePath, "r");
  if (!file) {
    server.send(500, "text/plain", "File Open Failed");
    return;
  }

  String jsContent = file.readString();
  file.close();

  jsContent.replace("@displayCycleDay@", String(CycleTimerData["CycleDay"]));
  server.send(200, "application/javascript", jsContent);

  // server.streamFile(file, "text/css");
}