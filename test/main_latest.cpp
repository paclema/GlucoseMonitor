#include <Arduino.h>

#include <Wire.h>
#include <OneButton.h>
// #include "heartRate.h" // Commented out - not available

// WiFi and client includes commented out - not using network features
// #include <ESP8266WiFi.h> //wifi library for esp
// #include <WiFiClientSecure.h> // Secure Wifi Client

// U8G2 display includes removed - not using display
// #include <U8g2lib.h>
// #include <U8x8lib.h>
// #ifdef U8X8_HAVE_HW_SPI
// #include <SPI.h>
// #endif
// #ifdef U8X8_HAVE_HW_I2C
// #include <Wire.h>
// #endif
// U8G2_SSD1306_128X64_NONAME_F_SW_I2C u8g2(U8G2_R0,/*clock=*/14,/*data=*/12,U8X8_PIN_NONE);
// MAX30105 removed


//----------Blood Glucose Variable----------
float A=0,beer=0,diff;
uint32_t irBuffer[100]; //infrared LED sensor data
uint32_t redBuffer[100];  //red LED sensor data
uint32_t un_ir_mean; //Mean infrared value
#define FreqS 25    //sampling frequency
#define BUFFER_SIZE (FreqS * 4) 
int32_t n_th1, n_npks,k=0,samp=0;
float final_res=0.0;   
int32_t an_ir_valley_locs[15] ;
int32_t n_peak_interval_sum;
float irmax=0.0,irmin=0.0;
bool first_sample = true; // Flag to initialize min/max values properly
//-----------------------------------------
//------------Button Variables-----------------
#define BUTTON_PIN D7
OneButton button(BUTTON_PIN, true); // true = button is active HIGH
bool saveDataRequested = false; // Flag set by button callback

// Callback function when button is clicked
void handleButtonClick() {
  saveDataRequested = true;
  Serial.println("Button clicked! Save data requested.");
}

//----Host & httpsPort (COMMENTED OUT - NOT USING NETWORK)------------
// const char* host = "script.google.com";
// const int httpsPort = 443;
//----------------------------------------
// WiFiClientSecure client; //Create a WiFiClientSecure object.

// String GAS_ID = ""; //Spreadsheet script ID

void setup()
{
  Serial.begin(115200);
  Serial.println("Glucose Monitor - Serial Debug Mode");
  
  // WiFi connection commented out - not using network features
  // WiFi.begin("[Ssid]", "[wifi_password]");//wifi conncetion 
  
  // OLED display code removed - not using display
  // u8g2.begin();
  // u8g2.enableUTF8Print();
  // u8g2.setFont(u8g2_font_smart_patrol_nbp_tf);
  // u8g2.setCursor(0,10);
  // u8g2.print("Booting....");
  // u8g2.sendBuffer();
  
  // Configure OneButton - D7 with external pull-down resistor
  // When pressed: 3.3V, when not pressed: 0V
  button.attachClick(handleButtonClick);
  button.setDebounceMs(50); // 50ms debounce
  
  Serial.println("OneButton configured on D7 (GPIO13)");
  Serial.println("Button logic: HIGH when pressed, LOW when not pressed");
  
  // Sensor initialization removed

}

// WiFi status function commented out - not using WiFi or display
/*
void wifistat()
{
  if(WiFi.status()== WL_CONNECTED)
  {
     u8g2.setFont(u8g2_font_open_iconic_all_2x_t);
      u8g2.drawGlyph(0,65,0x00f8);
     
  }
  else
  {
      u8g2.setFont(u8g2_font_streamline_all_t);
      u8g2.drawGlyph(0,64,0x0206);
  }
   client.setInsecure();
}
*/

void loop()
{
  // Update OneButton state - this handles debouncing and calls callbacks
  button.tick();
  
  long irValue = 0; // Sensor read removed
  long redV = 0;
  
  // Debug: Show button state occasionally (every 1000 loops to avoid spam)
  static int debugCounter = 0;
  debugCounter++;
  if (debugCounter >= 1000) {
    Serial.print("Button state (D7): ");
    Serial.print(digitalRead(BUTTON_PIN) ? "HIGH (3.3V)" : "LOW (0V)");
    Serial.print(" | Samples: ");
    Serial.println(samp);
    debugCounter = 0;
  }
  
  // Check if save data was requested by button callback
  if(saveDataRequested && samp>=10){
    saveDataRequested = false; // Reset flag
    
    Serial.println("=== SAVING DATA ===");
    Serial.print("Final glucose result: ");
    Serial.println(final_res);
    Serial.print("Sample count: ");
    Serial.println(samp);
    Serial.println("Data would be saved here (network disabled)");
    Serial.println("===================");
    
    // Reset sampling for next measurement
    // samp = 0; // Uncomment if you want to restart sampling after save
  }
  else if(saveDataRequested && samp<10) {
    saveDataRequested = false; // Reset flag
    Serial.println("Button pressed but not enough samples yet!");
    Serial.print("Current samples: ");
    Serial.print(samp);
    Serial.println(" (need at least 10)");
  }
  if (k>100) k==0;
//**********algo***********************

 if (irValue < 50000)
  {
      Serial.println(" No finger detected");
      // Reset all variables to initial state
      un_ir_mean=0.0;
      irmax=0.0;
      irmin=0.0;
      samp=0;
      k=0;
      A=0.0;
      beer=0.0;
      final_res=0.0;
      first_sample = true;
      // Clear buffer
      for(int i=0; i<100; i++) {
        irBuffer[i] = 0;
        redBuffer[i] = 0;
      }
      
      // Display code removed - not using display
      // u8g2.clearBuffer();
      // wifistat();
      // u8g2.setFont(u8g2_font_smart_patrol_nbp_tf);
      // u8g2.setCursor(30,10);
      // u8g2.print("No Finger ");
      // u8g2.setFont(u8g2_font_unifont_t_symbols);
      // u8g2.drawGlyph(60,35,0x2718);
      // u8g2.sendBuffer();
  }
  else
  {
    Serial.print("IR=");
    Serial.print(irValue);
    Serial.print(", RED=");
    Serial.print(redV);
    Serial.print(", A=");
    Serial.print(A, 2);
    Serial.print(", BGM=");
    Serial.print(beer, 2);
    Serial.print(", IR_Mean=");
    Serial.print(un_ir_mean);
    Serial.print(", IR_Max=");
    Serial.print(irmax, 2);
    Serial.print(", IR_Min=");
    Serial.print(irmin, 2);
    Serial.print(", Diff=");
    Serial.print(diff, 2);
  }
    Serial.println();

   
if (samp>10){
    final_res=beer;
    
    // Display code removed - not using display
    // u8g2.clearBuffer();
    // wifistat();
    // u8g2.setFont(u8g2_font_6x12_te);
    // u8g2.setCursor(0,10);
    // u8g2.print("Keep finger on sensor and");
    // u8g2.setCursor(0,30);
    // u8g2.print("Press Button to save");
    // u8g2.setCursor(20,50);
    // u8g2.print("Result:");
    // u8g2.setCursor(60,50);
    // u8g2.print(beer);
    // u8g2.sendBuffer();
    
    Serial.println("Sample ready! Keep finger on sensor and press button to save");
    Serial.print("Current result: ");
    Serial.println(beer);
  } 
  else  if (irValue > 50000)
  {
    // Display code removed - not using display
    // u8g2.clearBuffer();
    // wifistat();
    // u8g2.setFont(u8g2_font_smart_patrol_nbp_tf);
    // u8g2.setCursor(0,10);
    // u8g2.print("Sampling..");
    // u8g2.setCursor(80,10);
    // u8g2.print(samp);
    // u8g2.setCursor(30,60);
    // u8g2.print("Please Wait");
    // u8g2.setCursor(40,30);
    // u8g2.print(beer);
    // u8g2.sendBuffer();
    
    Serial.print("Sampling.. ");
    Serial.print(samp);
    Serial.print("/10 - Current reading: ");
    Serial.print(beer, 2);
    if(first_sample) {
      Serial.print(" (initializing)");
    } else if(diff < 1.0) {
      Serial.print(" (low signal variance)");
    }
    Serial.println();
   int bufferlenght=100;
      for (byte i=0;i< bufferlenght;i++){
      redBuffer[i]=0;
      irBuffer[i]=0;
    }
  // Calculate mean of current IR reading from buffer
  un_ir_mean = 0;
  for(int i = 0; i < 100; i++) {
    un_ir_mean += irBuffer[i];
  }
  un_ir_mean = un_ir_mean / 100;
  
  // Initialize min/max on first valid sample
  if(first_sample && un_ir_mean > 0) {
    irmax = un_ir_mean;
    irmin = un_ir_mean;
    first_sample = false;
    Serial.println("First sample - initializing min/max values");
  }
  
  // Update min/max values
  if(un_ir_mean > irmax) {
    irmax = un_ir_mean;
  }
  if(un_ir_mean < irmin && un_ir_mean > 0) {
    irmin = un_ir_mean;
  }
  
  // Calculate difference and avoid division by zero
  diff = (irmax - irmin);
  
  if(diff > 0 && un_ir_mean > 0) {
    A = log(un_ir_mean / diff); // Beer Lambert's law
    
    // Check for valid A value before calculating beer
    if(!isnan(A) && !isinf(A) && A > 0) {
      beer = (A / (2.303 * 0.0555)); // Beer lambert's law
      
      // Sanity check for beer value
      if(isnan(beer) || isinf(beer) || beer < 0 || beer > 1000) {
        beer = 0.0;
        Serial.println("Invalid beer calculation - reset to 0");
      }
    } else {
      beer = 0.0;
      Serial.println("Invalid A value - reset beer to 0");
    }
  } else {
    A = 0.0;
    beer = 0.0;
    if(samp > 2) { // Only show message after a few samples
      Serial.println("Insufficient difference between min/max - waiting for more samples");
    }
  }
  }
  k++;
  samp++;
}

// Subroutine for sending data to Google Sheets - COMMENTED OUT (NOT USING NETWORK)
/*
void sendData(float res) {
  Serial.println("==========");
  Serial.print("connecting to ");
  Serial.println(host);
  
  //-----Connect to Google host--------------
  if (!client.connect(host, httpsPort)) {
    Serial.println("connection failed");
    return;
  }
 

  //--------Processing data and sending data------------------
  String string_res =  String(res);
  String url = "https://script.google.com/macros/s/" + GAS_ID + "/exec?res=" + string_res;
  Serial.print("requesting URL: ");
  Serial.println(url);

  client.print(String("GET ") + url + " HTTP/1.1\r\n" +
         "Host: " + host + "\r\n" +
         "User-Agent: BuildFailureDetectorESP8266\r\n" +
         "Connection: close\r\n\r\n");

  Serial.println("request sent");
  //----------------------------------------

  //----Checking whether the data was sent successfully or not---
  while (client.connected()) {
    String line = client.readStringUntil('\n');
    if (line == "\r") {
      Serial.println("Data Sent");
      break;
    }
  }
  String line = client.readStringUntil('\n');
  if (line.startsWith("{\"state\":\"success\"")) {
    Serial.println("esp8266/Arduino CI successfull!");
  } else {
    Serial.println("esp8266/Arduino CI has failed");
  }
  Serial.print("reply was : ");
  Serial.println(line);
  Serial.println("closing connection");
  Serial.println("==========");
  Serial.println();
  //----------------------------------------
}
*/ 
//==============================================================================