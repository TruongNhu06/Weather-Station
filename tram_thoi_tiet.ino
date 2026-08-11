#define BLYNK_TEMPLATE_ID "TMPL6G08pmAO4"
#define BLYNK_TEMPLATE_NAME "TRAM THOI TIET"
#define BLYNK_AUTH_TOKEN "DIEN_TOKEN_CUA_BAN_VAO_DAY"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

#define DHTPIN 27
#define DHTTYPE DHT11

#define CAL_TEMP -1
#define CAL_HUMI 7

char ssid[] = "DIEN_TEN_WIFI_CUA_BAN";
char pass[] = "DIEN_MAT_KHAU_CUA_BAN";

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
DHT dht(DHTPIN, DHTTYPE);

float nhietDo = 0;
float doAm = 0;

String duBao = "";

bool daGuiCanhBao = false;

int viTriChu = 128;

unsigned long timeChu = 0;
unsigned long timeCamBien = 0;

String duDoanMua(float t, float h)
{
    if (h >= 90)
        return "KHA NANG MUA CAO";

    else if (h >= 80)
        return "CO THE MUA";

    else if (h >= 70)
        return "NHIEU MAY";

    else if (t >= 32 && h < 60)
        return "TROI NANG";

    else
        return "ON DINH";
}

void guiCanhBao()
{
    if (!Blynk.connected())
        return;

    if ((nhietDo >= 35 || doAm >= 90) && !daGuiCanhBao)
    {
        String thongBao = "";
        thongBao += "TRAM THOI TIET\n";
        thongBao += "Nhiet do: " + String(nhietDo, 1) + " C\n";
        thongBao += "Do am: " + String(doAm, 0) + " %\n";
        thongBao += "Du bao: " + duBao;

        Blynk.logEvent("thoi_tiet", thongBao);

        Serial.println(thongBao);

        daGuiCanhBao = true;
    }

    if (nhietDo < 35 && doAm < 90)
    {
        daGuiCanhBao = false;
    }
}
void capNhatCamBien()
{
    float t = dht.readTemperature();
    float h = dht.readHumidity();

    if (isnan(t) || isnan(h))
    {
        Serial.println("Loi doc DHT11");
        Blynk.virtualWrite(V2, "LOI CAM BIEN");
        return;
    }

    nhietDo = t + CAL_TEMP;
    doAm = h + CAL_HUMI;

    doAm = constrain(doAm, 0, 100);

    duBao = duDoanMua(nhietDo, doAm);

    if (Blynk.connected())
    {
        Blynk.virtualWrite(V0, nhietDo);
        Blynk.virtualWrite(V1, doAm);
        Blynk.virtualWrite(V2, duBao);
    }

    guiCanhBao();

    Serial.println("----------------------------");
    Serial.print("Nhiet do : ");
    Serial.print(nhietDo, 1);
    Serial.println(" C");

    Serial.print("Do am    : ");
    Serial.print(doAm, 0);
    Serial.println(" %");

    Serial.print("Du bao   : ");
    Serial.println(duBao);
}

void hienThiOLED()
{
    display.clearDisplay();

    display.setTextColor(WHITE);

    display.setTextSize(1);
    display.setCursor(18, 0);
    display.println("TRAM THOI TIET");

    display.drawLine(0, 12, 128, 12, WHITE);

    display.setTextSize(2);

    display.setCursor(0, 18);
    display.print("T:");
    display.print(nhietDo, 1);
    display.print("C");

    display.setCursor(0, 40);
    display.print("H:");
    display.print(doAm, 0);
    display.print("%");

    display.setTextSize(1);

    if (millis() - timeChu >= 10)
    {
        viTriChu -= 2;
        timeChu = millis();
    }

    if (viTriChu < -120)
        viTriChu = 128;

    display.setCursor(viTriChu, 56);
    display.print("THOI TIET: ");
    display.print(duBao);

    display.display();
}

void setup()
{
    Serial.begin(115200);

    Wire.begin(21, 22);

    dht.begin();

    if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C))
    {
        while (1);
    }

    display.clearDisplay();
    display.setTextColor(WHITE);
    display.setTextSize(1);
    display.setCursor(15, 25);
    display.println("WEATHER STATION");
    display.display();

    delay(2000);

    Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop()
{
    Blynk.run();

    if (!Blynk.connected())
        Blynk.connect();

    if (millis() - timeCamBien >= 2000)
    {
        capNhatCamBien();
        timeCamBien = millis();
    }

    hienThiOLED();
}
