#include <LiquidCrystal.h>
LiquidCrystal lcd(13, 12, 11, 10, 9, 8);


int ir1 = 2;
int ir2 = 3;

int load1 = 7;
int load2 = 6;
int load3 = 5;

int a = 0;


char gchr = 'x';

int sti = 0;
String inputString = "";         // a string to hold incoming data
boolean stringComplete = false;  // whether the string is complete

unsigned char rcv;

// Function to wait for an 'OK' response from the Wi-Fi module (indefinitely)
void okcheck() {
  while (true) {  // Keep checking until we get an 'OK' response
    if (Serial.available() > 0) {
      if (Serial.read() == 'K') {
        return;  // Command acknowledged
      }
    }
    // Optional: You can add a small delay to avoid hogging the CPU
    delay(100);
  }
}

// Send AT commands to the Wi-Fi module with optional delay
void sendcommand(const String& command, int delayMs = 500) {
  Serial.write(command.c_str());
  Serial.write("\r\n");
  okcheck();       // Wait for 'OK' response
  delay(delayMs);  // Delay after command execution
}

void send_telnet_robot_controls() {
  // Construct the command string with each command on a new line
  String commands = "*f#: forward\n";
  commands += "*b#: backward\n";
  commands += "*r#: right\n";
  commands += "*l#: left\n";
  commands += "*s#: stop\n";
  commands += "*0#: pump-off\n";
  commands += "*1#: pump-on\n";

  Serial.write("AT+CIPSEND=0,");
  Serial.write(String(commands.length() + 2).c_str());  // Length of message + 2 for newlines
  Serial.write("\r\n");
  delay(1000);
  Serial.println(commands);  // Send the message with newline
  Serial.write("\r\n");      // Ensure there's a new line
  delay(1000);
}

// Send alert messages over Telnet
void send_telnet_alert(const String& message) {
  Serial.write("AT+CIPSEND=0,");
  Serial.write(String(message.length() + 2).c_str());  // Length of message + 2 for newlines
  Serial.write("\r\n");
  delay(2000);
  Serial.println(message);  // Send the message with newline
  Serial.write("\r\n");     // Ensure there's a new line
  delay(3000);
}

// Send sensor data over Telnet
void send_telnet_data(int temp, int humi) {
  String message = "Temp: " + String(temp) + ", Humidity: " + String(humi);
  Serial.write("AT+CIPSEND=0,");
  Serial.write(String(message.length() + 2).c_str());  // Length of message + 2 for newlines
  Serial.write("\r\n");
  delay(500);
  Serial.println(message);  // Send the message with newline
  Serial.write("\r\n");     // Ensure there's a new line
  delay(1500);
}

// Initialize Wi-Fi connection
void wifi_init() {

  sendcommand("AT");                                      // Send AT command to check if the module is responsive
  sendcommand("AT+CWSAP=\"Adv_projects_hub\",\"\",5,0");  // Open Wi-Fi network with SSID "Adv_projects_hub" and no password
  sendcommand("ATE0");                                    // Disable echo (to avoid repeated command responses)
  sendcommand("AT+CIPSERVER=1,23");                       // Start a server on port 23 (Telnet)

  /*
  sendcommand("AT");              // Check if module is responding
  sendcommand("ATE0");            // Turn off echo
  sendcommand("AT+CWMODE=2");     // Set Wi-Fi mode to Station
  sendcommand("AT+CIPMUX=1");     // Enable multiple connections
  sendcommand("AT+CIPSERVER=1,23"); // Start server on port 23

*/

  lcd.clear();
  lcd.print("Waiting For");
  lcd.setCursor(0, 1);
  lcd.print("Connection");

  // Wait for the connection acknowledgment
  while (true) {
    rcv = Serial.read();
    if (rcv == 'C') {  // Check for the connection indication
      break;           // Exit loop when connection is acknowledged
    }
  }

  lcd.clear();
  lcd.print("Connected");
  delay(2000);
  lcd.clear();
}

void title_display() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("WELCOME TO THE");
  lcd.setCursor(0, 1);
  lcd.print("      PROJECT     ");
  delay(3000);
  lcd.clear();
  lcd.print("WIFI INIT....");
}

// Process serial commands received via Wi-Fi
void processSerialCommands() {
  switch (gchr) {
    case '1':  // Turn Load on
      send_telnet_alert("Load On");
      lcd.setCursor(0, 1);
      lcd.print("Load ON         ");
      break;
    case '2':  // Turn Load off
      send_telnet_alert("Load Off");
      lcd.setCursor(0, 1);
      lcd.print("Load OFF        ");
      break;
    default:
      send_telnet_alert("Unknown Command");
      break;
  }
}

// Serial event to handle incoming commands via Wi-Fi
void serialEvent() {
  while (Serial.available()) {
    char inChar = (char)Serial.read();
    if (inChar == '*') {  // Command start
      sti = 1;
      inputString = "";  // Clear input string
      inputString += inChar;
    }
    if (sti == 1) {  // Append characters to input
      inputString += inChar;
    }
    if (inChar == '#') {  // Command end
      sti = 0;
      gchr = inputString[2];  // Extract the command character
      stringComplete = true;
    }
  }
}


void setup() {
  lcd.begin(16, 2);
  Serial.begin(9600);

  pinMode(ir1, INPUT);
  pinMode(ir2, INPUT);

  pinMode(load1, OUTPUT);
  pinMode(load2, OUTPUT);
  pinMode(load3, OUTPUT);

  digitalWrite(ir1, HIGH);
  digitalWrite(ir2, HIGH);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("    welcome ");
  delay(100);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("ENRGY SAV SYS IN");
  lcd.setCursor(0, 1);
  lcd.print("CLS USING SENSOR");
  delay(200);
  lcd.clear();
  lcd.clear();
  wifi_init();  // Automatically initialize Wi-Fi
  lcd.clear();
}

int vlc_count = 0;

void loop() {
  lcd.setCursor(0, 0);
  lcd.print("COUNT:");
  lcd.setCursor(6, 0);
  lcd.print(a);
  lcd.print("  ");
  if (digitalRead(ir1) == 0) {
    a++;
    lcd.setCursor(6, 0);
    lcd.print(a);
    lcd.print("  ");
  }
  if (digitalRead(ir2) == 0) {
    a--;
    lcd.setCursor(6, 0);
    lcd.print(a);
    lcd.print("  ");
  }
  delay(200);

  send_telnet_alert("Count: " + a);

  if ((a > 1) && (a <= 4)) {
    digitalWrite(load1, 1);
  } else if ((a >= 5) && (a <= 8)) {
    digitalWrite(load1, 1);
    digitalWrite(load2, 1);
  }

  else if ((a >= 9) && (a < 11)) {
    digitalWrite(load1, 1);
    digitalWrite(load2, 1);
    digitalWrite(load3, 1);
  } else {
    digitalWrite(load1, 0);
    digitalWrite(load2, 0);
    digitalWrite(load3, 0);
  }
}
