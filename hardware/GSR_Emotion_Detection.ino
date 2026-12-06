
#include <Wire.h>
#include <U8g2lib.h>

#define GSR_PIN A0
#define NUM_SAMPLES 20

// OLED Display: SSD1306 128x32 using I2C
U8G2_SSD1306_128X32_UNIVISION_F_HW_I2C u8g2(
    U8G2_R0,
    U8X8_PIN_NONE
);

// Participant Details
char name[20];
int age;
char gender;

// GSR Data Collection
int sampleCount = 0;
long gsrSum = 0;

// Emotion and Advice
const char* emotion;
const char* advice;

// Execution Stages
int stage = 0;

/*
0 = Name
1 = Age
2 = Gender
3 = Collect GSR
4 = Process & Display
*/

void setup()
{
    Serial.begin(9600);
    Wire.begin();
    u8g2.begin();

    analogReadResolution(12);

    // Initial OLED Display
    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_ncenB08_tr);
    u8g2.drawStr(0, 20, "GSR Emotion System");
    u8g2.sendBuffer();

    delay(2000);

    Serial.println("Enter Name:");
}

void loop()
{
    // Stage 0: Read Name
    if (stage == 0 && Serial.available())
    {
        int len = Serial.readBytesUntil(
            '\n', name, sizeof(name) - 1
        );

        name[len] = '\0';

        stage = 1;
        Serial.println("Enter Age:");
    }

    // Stage 1: Read Age
    else if (stage == 1 && Serial.available())
    {
        age = Serial.parseInt();

        while (Serial.available())
            Serial.read();

        stage = 2;
        Serial.println("Enter Gender (M/F):");
    }

    // Stage 2: Read Gender
    else if (stage == 2 && Serial.available())
    {
        char c = Serial.read();

        if (c == 'M' || c == 'm' || c == 'F' || c == 'f')
        {
            gender = (c == 'm') ? 'M' :
                     (c == 'f') ? 'F' : c;

            while (Serial.available())
                Serial.read();

            sampleCount = 0;
            gsrSum = 0;

            stage = 3;

            Serial.println("Collecting 20 GSR readings...");
            delay(500);
        }
    }

    // Stage 3: Collect GSR Readings
    else if (stage == 3)
    {
        if (sampleCount < NUM_SAMPLES)
        {
            int gsr = analogRead(GSR_PIN);

            gsrSum += gsr;
            sampleCount++;

            // Display Reading Progress
            u8g2.clearBuffer();
            u8g2.setFont(u8g2_font_6x12_tf);

            u8g2.drawStr(0, 12, "Reading GSR");

            u8g2.setCursor(0, 28);
            u8g2.print("Sample ");
            u8g2.print(sampleCount);
            u8g2.print("/20 (");
            u8g2.print(gsr);
            u8g2.print(")");

            u8g2.sendBuffer();

            delay(500);
        }
        else
        {
            stage = 4;
        }
    }

    // Stage 4: Process Data and Display Emotion
    else if (stage == 4)
    {
        int avgGsr = gsrSum / NUM_SAMPLES;

        // Emotion Classification (Matches ML Notebook)
        if (avgGsr < 200)
        {
            emotion = "CALM";
            advice = "Maintain";
        }
        else if (avgGsr < 1000)
        {
            emotion = "NORMAL";
            advice = "Relax";
        }
        else
        {
            emotion = "STRESSED";
            advice = "Breathe";
        }

        // Send Participant Data through Serial Monitor
        Serial.print(name);
        Serial.print(",");
        Serial.print(age);
        Serial.print(",");
        Serial.print(gender);
        Serial.print(",");
        Serial.println(avgGsr);

        // Display Results on OLED
        u8g2.clearBuffer();
        u8g2.setFont(u8g2_font_5x8_tf);

        u8g2.setCursor(0, 8);
        u8g2.print("Name: ");
        u8g2.print(name);

        u8g2.setCursor(0, 16);
        u8g2.print("Emotion: ");
        u8g2.print(emotion);
        u8g2.print(" (");
        u8g2.print(avgGsr);
        u8g2.print(")");

        u8g2.setCursor(0, 24);
        u8g2.print("Advice: ");
        u8g2.print(advice);

        u8g2.sendBuffer();

        Serial.println("Done. Press RESET for next user.");

        while (1);
    }
}
