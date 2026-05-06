#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <EEPROM.h>

ESP8266WebServer server(80);

struct Credentials {
  char ssid[32];
  char password[32];
  char smtpUser[64];
  char smtpPass[64];
  char smtpServer[64];
  int smtpPort;
  char receiverEmail[64];
};

Credentials creds;

void saveCredentialsToEEPROM() {
  EEPROM.put(0, creds);
  EEPROM.commit();
  Serial.println("✅ Credentials saved to EEPROM.");
}

void loadCredentialsFromEEPROM() {
  EEPROM.get(0, creds);
  Serial.println("🔍 Loaded from EEPROM:");
  Serial.println("SSID: " + String(creds.ssid));
  Serial.println("SMTP User: " + String(creds.smtpUser));
}

void handleRoot() {
  String html = R"=====(
    <html><head><title>ESP8266 Setup</title></head><body>
    <h2>Enter Credentials</h2>
    <form action="/save" method="post">
      SSID: <input name="ssid"><br>
      WiFi Password: <input name="password"><br><br>
      SMTP User: <input name="smtpUser"><br>
      SMTP Password: <input name="smtpPass"><br>
      SMTP Server: <input name="smtpServer"><br>
      SMTP Port: <input name="smtpPort" type="number"><br>
      Receiver Email: <input name="receiverEmail"><br><br>
      <input type="submit" value="Save">
    </form>
    </body></html>
  )=====";
  server.send(200, "text/html", html);
}

void handleSave() {
  if (server.method() == HTTP_POST) {
    strncpy(creds.ssid, server.arg("ssid").c_str(), sizeof(creds.ssid));
    strncpy(creds.password, server.arg("password").c_str(), sizeof(creds.password));
    strncpy(creds.smtpUser, server.arg("smtpUser").c_str(), sizeof(creds.smtpUser));
    strncpy(creds.smtpPass, server.arg("smtpPass").c_str(), sizeof(creds.smtpPass));
    strncpy(creds.smtpServer, server.arg("smtpServer").c_str(), sizeof(creds.smtpServer));
    creds.smtpPort = server.arg("smtpPort").toInt();
    strncpy(creds.receiverEmail, server.arg("receiverEmail").c_str(), sizeof(creds.receiverEmail));

    saveCredentialsToEEPROM();

    server.send(200, "text/html", "<h2>✅ Credentials Saved! You can now restart the ESP.</h2>");
    Serial.println("✔️ Data saved via web form.");
  }
}

void setup() {
  Serial.begin(115200);
  EEPROM.begin(sizeof(Credentials));

  WiFi.mode(WIFI_AP);
  WiFi.softAP("ESP8266_Setup");

  Serial.println("🔧 Access Point Started");
  Serial.println("IP: " + WiFi.softAPIP().toString());

  server.on("/", handleRoot);
  server.on("/save", handleSave);
  server.begin();
  Serial.println("🌐 Web server started");
}

void loop() {
  server.handleClient();
}
