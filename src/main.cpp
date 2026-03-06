#define USE_NIMBLE
#include <Arduino.h>
#include <BleKeyboard.h>

// Name your keyboard here
BleKeyboard bleKeyboard("Stream deck", "by E.Marwan", 100);

#define btn1 4
#define btn2 5
#define btn3 6

void setup()
{
  Serial.begin(115200);
  Serial.println("start saving time");

  pinMode(btn1, INPUT_PULLUP);
  pinMode(btn2, INPUT_PULLUP);
  pinMode(btn3, INPUT_PULLUP);

  bleKeyboard.begin();
}

void loop()
{

  if (bleKeyboard.isConnected())
  {

    // notion shortcut
    if (digitalRead(btn1) == LOW)
    {
      Serial.println("Notion");

      bleKeyboard.press(KEY_LEFT_CTRL);
      bleKeyboard.press(KEY_LEFT_ALT);
      bleKeyboard.press('n');

      delay(100);
      bleKeyboard.releaseAll();
      
      // for not repeating action
      while (digitalRead(btn1) == LOW)
      {
        delay(10);
      }
    }

    //  Arduino IDE Shortcut
    if (digitalRead(btn2) == LOW)
    {
      Serial.println("");
      bleKeyboard.press(KEY_LEFT_CTRL);
      bleKeyboard.press(KEY_LEFT_ALT);
      bleKeyboard.press('a');
      delay(100);
      bleKeyboard.releaseAll();

      // for not repeating action
      while (digitalRead(btn2) == LOW)
      {
        delay(10);
      }
    }

    //  VS Code Shortcut
    if (digitalRead(btn3) == LOW)
    {
      Serial.println("VS Code");
      bleKeyboard.press(KEY_LEFT_CTRL);
      bleKeyboard.press(KEY_LEFT_ALT);
      bleKeyboard.press('v');
      delay(100);
      bleKeyboard.releaseAll();

      // for not repeating action
      while (digitalRead(btn3) == LOW)
      {
        delay(10);
      } 
    }
  }
  else
  {
    // If not connected to Bluetooth, print a message every 2 seconds
    static unsigned long lastTime = 0;
    if (millis() - lastTime > 2000)
    {
      Serial.println("Waiting for Bluetooth connection...");
      lastTime = millis();
    }
  }
}