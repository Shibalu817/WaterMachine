
void RunWebServer() {

  server.on("/", handleRoot);
  // server.on("/style.css", handleCss);
  server.on("/startupMachine", startupMachine);
  server.on("/shutdownMachine", shutdownMachine);
  server.on("/getMachineStatus", getMachineStatus);
  server.on("/post", HTTP_POST, handlePostRequest);

  server.begin();

  Serial.println("HTTP server started");
}

