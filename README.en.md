# DIY WALL-E Robot

[简体中文](README.md) | English

By **李不胖谁胖** on Bilibili. You can follow along with my video tutorials, ask the AI build assistant on the project website, or join the QQ group **757384775**. [Project website](https://werfamily.fun/posts/walle-diy/)

## Overview

![The finished 3D-printed WALL-E robot](images/walle/product-overview-studio-20261026.png)

If you grew up watching *WALL-E*, you might have wanted a little robot of your own. I did. This guide walks you through the parts and the code that bring WALL-E's tracks, joints, lights, and sounds to life. It's a fun winter-break project to build with your kids, and it might just make the kids next door jealous.

[Parts list](#bill-of-materials) · [Remote control](#1-remote-control) · [Track motors](#2-track-motors) · [Servos](#3-servo-control) · [Optional modules](#4-optional-modules) · [Troubleshooting](#troubleshooting)

## Bill of materials

Reference prices are in Chinese yuan (CNY).

| No. | Part | Purpose | Qty. | Unit price | Subtotal | Notes |
| ---: | --- | --- | ---: | ---: | ---: | --- |
| 1 | Arduino Uno R3 | Main controller | 1 | 16.4 | 16.4 | |
| 2 | ESP32-C3 development board | Connects to the server over MQTT | 1 | 9.9 | 9.9 | |
| 3 | L298N dual H-bridge motor driver | Drives the track motors | 1 | 6.4 | 6.4 | |
| 4 | PCA9685 16-channel servo driver | Drives the servos | 1 | 12.5 | 12.5 | |
| 5 | Portable Wi-Fi hotspot | Provides Wi-Fi | 1 | 15 | 15 | |
| 6 | 12 V to 5 V DC–DC buck converter | Provides a 5 V supply from 12 V | 1 | 5.9 | 5.9 | |
| 7 | 12 V 370 offset-shaft gearmotor, 107 rpm | Drives the tracks | 2 | 15 | 30 | Choose the offset-shaft version. |
| 8 | Three-cell 18650 battery holder | Holds the batteries | 1 | 1.2 | 1.2 | |
| 9 | 18650 cell | Three cells in series supply the 12 V rail | 3 | 8 | 24 | |
| 10 | 18650 battery charger | | 1 | 10 | 10 | |
| 11 | SG90 9 g servo | Moves the joints | 7 | 3.79 | 26.53 | |
| 12 | 5.5 mm male DC barrel plug | Battery pack output connector | 2 | 0.3 | 0.6 | |
| 13 | Black PETG-ECO filament | Tracks and motor mounts | 1 | 35 | 35 | My rough estimate for all three colors together is 1.2 kg. |
| 14 | Gray PETG-ECO filament | Head | 1 | 35 | 35 | |
| 15 | Caterpillar-yellow PETG-ECO filament | Body | 1 | 35 | 35 | |
| 16 | ASR PRO voice module with speaker | Speech recognition | 1 | 28.9 | 28.9 | Optional voice control |
| 17 | 1.3-inch color TFT display | Weather clock display | 1 | 12.9 | 12.9 | Optional weather clock |
| 18 | ESP8266 development board | Weather clock controller | 1 | 13.3 | 13.3 | Optional weather clock |
| 19 | 5 V laser module | Eye light | 1 | 0.65 | 0.65 | Optional |
| 20 | Wi-Fi camera | Streams video over the network | 1 | 20 | 20 | Optional |
| 21 | Mini MP3 Player | Plays music | 1 | 3.8 | 3.8 | Optional |
| 22 | MFRC522 RFID module | Contactless tag identification | 1 | 3.9 | 3.9 | Optional |
| 23 | DHT11 temperature sensor | Measures temperature | 1 | 2.5 | 2.5 | Optional |
| 24 | Rocker switch | Power switch | 1 | 0.5 | 0.5 | Optional |
| 25 | 3 W, 8 Ω speaker | Plays music | 1 | 4.2 | 4.2 | Optional |
| 26 | Cloud server with 1 vCPU and 2 GB RAM | Hosts the MQTT broker and web controller | 1 | 69 | 69 | Optional |
| 27 | Acrylic paint set (12 colors) | Paints the body | 1 | 1.8 | 1.8 | Optional |
| | | | | **Total** | **424.88** | |

For a basic build with working tracks and moving joints, I estimate the hardware cost at about **CNY 160**. Pick the optional modules according to what you want your WALL-E to do.

### Tools and supplies

The prices above exclude these tools and small items.

| No. | Item |
| ---: | --- |
| 1 | Hot glue gun |
| 2 | Multimeter |
| 3 | Soldering iron |
| 4 | Combination pliers |
| 5 | microSD (TF) card and card reader |
| 6 | Paper clips |
| 7 | M3 standoffs and nuts |
| 8 | 502 cyanoacrylate glue (super glue) |
| 9 | Dupont jumper wires, male-to-female and female-to-female |

### Software used in this build

- Write and upload the firmware with the Arduino IDE.
- The web controller uses Element Plus, Vue 3, Vite, and TypeScript.
- The server runs Linux, Nginx, Docker, and EMQX.

## 1. Remote control

### 1.1 Set up the Arduino IDE

1. Install the Arduino IDE. The Arduino Chinese community also provides an illustrated installation guide. [Arduino website](https://www.arduino.cc/) · [Arduino Chinese community](https://arduino.me/) · [Installation guide](https://arduino.me/s/arduino-getting-started?aid=125)
2. Open **File → Preferences → Additional Boards Manager URLs** and add these two package indexes. The mirrors from the Arduino Chinese community can help if GitHub downloads are slow or fail.

```text
http://arduino.me/packages/esp8266.json
https://arduino.me/packages/esp32.json
```

3. Install the Blinker library. If installation from the IDE fails, use the offline package. [Setup guide](https://www.diandeng.tech/doc/getting-start-esp32-wifi) · [Blinker website](https://www.diandeng.tech/home) · [Blinker on GitHub](https://github.com/blinker-iot) · [Offline ZIP](https://www.diandeng.tech/sdk/blinker-library-0.3.10230510.zip)
4. Install board support for the ESP32 and ESP8266. If you're using the shared Windows installers, run the corresponding `.exe` for each board family.
5. Install the USB-to-serial driver for the chip on your board. The Hezhou (LuatOS) ESP32-C3 used here needs the CH343 driver. The shared files also include drivers for common CH34x and CP21xx chips. If yours uses a different chip, look up its part number and install the matching driver.

### 1.2 Control WALL-E with the Blinker app

1. Create a standalone device in Blinker. Copy its device key into the sketch.

```cpp
// Blinker device key
char auth[] = "xxxxxxxx";
```

2. Open the WALL-E device in the app and replace its dashboard configuration with the following import string. Copy the whole line, including the special characters.

```text
{¨version¨¨2.0.0¨¨config¨{¨headerColor¨¨transparent¨¨headerStyle¨¨dark¨¨background¨{¨img¨¨assets/img/headerbg.jpg¨¨isFull¨«}}¨dashboard¨|{¨type¨¨tex¨¨t0¨¨blinker入门示例¨¨t1¨¨文本2¨¨bg¨Ë¨ico¨´´¨cols¨Í¨rows¨Ê¨key¨¨tex-272¨´x´É´y´É¨speech¨|÷¨lstyle¨Ê¨clr¨¨#FFF¨}{ßC¨btn¨ßJ¨fas fa-arrow-alt-down¨¨mode¨ÉßE¨后退¨ßGßHßIÉßKËßLËßM¨btn-back¨´x´Ì´y´¤FßPÉßQ¨#076EEF¨}{ßCßSßJ¨fas fa-arrow-alt-up¨ßUÉßE¨前进¨ßGßHßIÉßKËßLËßM¨btn-go¨´x´Ì´y´¤BßQßXßPÉ}{ßCßSßJ¨fal fa-power-off¨ßUÉßE¨急停¨ßGßHßIÉßKËßLËßM¨btn-stop¨´x´Ì´y´¤DßQ¨#EA0909¨ßPÉ}{ßCßSßJ¨fas fa-arrow-alt-right¨ßUÉßE¨向右¨ßGßHßIÉßKËßLËßM¨btn-right¨´x´Î´y´¤DßPÉßQßX}{ßCßSßJ¨fas fa-arrow-alt-left¨ßUÉßE¨向左¨ßGßHßIÉßKËßLËßM¨btn-left¨´x´Ê´y´¤DßQßXßPÉ}{ßCßSßJ¨fad fa-arrow-alt-circle-up¨ßUÉßE¨抬脖子¨ßGßHßIÉßKËßLËßM¨btn-nick-up¨´x´Ì´y´ÏßQ¨#FBA613¨}{ßCßSßJ¨fad fa-arrow-alt-circle-down¨ßUÉßE¨低脖子¨ßGßHßIÉßKËßLËßM¨btn-nick-down¨´x´Ì´y´ÑßQßoßPÉ}{ßCßSßJ¨fad fa-arrow-alt-up¨ßUÉßE¨左手上¨ßGßHßIÉßKËßLËßM¨btn-left-hand-up¨´x´É´y´ÒßQ¨#00A90C¨ßPÉ}{ßCßSßJßsßUÉßE¨右手上¨ßGßHßIÉßKËßLËßM¨btn-right-hand-up¨´x´Ï´y´ÒßQßv}{ßCßSßJ¨fad fa-arrow-alt-down¨ßUÉßE¨左手下¨ßGßHßIÉßKËßLËßM¨btn-left-hand-down¨´x´É´y´¤BßPÉßQßv}{ßCßSßJßyßUÉßE¨右手下¨ßGßHßIÉßKËßLËßM¨btn-right-hand-down¨´x´Ï´y´¤BßQßv}{ßCßSßJ¨fad fa-arrow-alt-circle-left¨ßUÉßE¨左转头¨ßGßHßIÉßKËßLËßM¨btn-head-left¨´x´Ê´y´ÐßQßo}{ßCßSßJ¨fad fa-arrow-alt-circle-right¨ßUÉßE¨右转头¨ßGßHßIÉßKËßLËßM¨btn-head-right¨´x´Î´y´ÐßPÉßQßo}{ßCßSßJßyßUÉßE´低头´ßGßHßIÉßKËßLËßM¨btn-head-down¨´x´Ì´y´ÍßQßoßPÉ}{ßCßSßJßsßUÉßE´抬头´ßGßHßIÉßKËßLËßM¨btn-head-up¨´x´Ì´y´ËßQßo}{ßCßSßJ¨fad fa-user-robot¨ßUÉßE¨动作1¨ßGßHßIÉßKËßLËßM¨btn-act1¨´x´É´y´ÎßQßXßPÉ}{ßCßSßJ¨fad fa-redo-alt¨ßUÉßE¨动作复位¨ßGßHßIÉßKËßLËßM¨btn-reset¨´x´Ï´y´ÎßPÉßQßX}{ßCßSßJ¨fad fa-lightbulb-on¨ßUÉßE´激光´ßGßHßIÉßKËßLËßM¨btn-led¨´x´É´y´ÌßPÉßQße}{ßCßSßJ¨fad fa-thermometer-three-quarters¨ßUÉßE´温度´ßGßHßIÉßKËßLËßM¨btn-tem¨´x´Ï´y´ÌßPÉßQßv}{ßC¨deb¨ßUÉßIÉßKÑßLÌßM¨debug¨´x´É´y´¤H}÷¨actions¨|¦¨cmd¨¦¨switch¨‡¨text¨‡´on´¨打开?name¨¨off¨¨关闭?name¨—÷¨triggers¨|{¨source¨ß1P¨source_zh¨¨开关状态¨¨state¨|´on´ß1S÷¨state_zh¨|´打开´´关闭´÷}÷´rt´|÷}
```

The imported dashboard uses Chinese labels. Use these pairs to find the controls.

| Controls on the dashboard | Meaning |
| --- | --- |
| blinker入门示例 / 文本2 | Blinker starter example / Text 2 (widget labels) |
| 前进 / 后退 / 急停 | Forward / reverse / emergency stop |
| 向左 / 向右 | Turn left / right |
| 抬脖子 / 低脖子 | Raise / lower the neck |
| 左转头 / 右转头 | Turn the head left / right |
| 抬头 / 低头 | Tilt the head up / down |
| 左手上 / 左手下 | Raise / lower the left arm |
| 右手上 / 右手下 | Raise / lower the right arm |
| 动作1 / 动作复位 | Run motion sequence 1 / reset the joints |
| 激光 / 温度 | Eye laser / temperature |
| 打开 / 关闭 / 开关状态 | On / off / switch state |

3. Flash the control sketch to the ESP32-C3. If you're using a different board, change the pin definitions to match it or the sketch may fail to compile. [LuatOS ESP32-C3 board documentation](https://wiki.luatos.com/chips/esp32c3/index.html)

Set the Blinker device key, Wi-Fi network name, and Wi-Fi password in `ESP32_Blinker.ino`.

```cpp
// Blinker device key
char auth[] = "xxxxxxxx";
// Wi-Fi network name
char ssid[] = "xxxxxx";
// Wi-Fi password
char pswd[] = "xxxxx";
```

Install the following libraries in the Arduino IDE before uploading the sketch to the ESP32-C3.

```text
Blinker
DHT sensor library
Adafruit Unified Sensor
EspSoftwareSerial
```

Follow this sequence when flashing the LuatOS ESP32-C3.

1. Set **Flash Mode** to **DIO**.
2. Set **USB CDC On Boot** to **Enabled** so you can use the Serial Monitor for debugging.
3. Hold the onboard **BOOT** button while applying power to enter download mode. Both onboard LEDs should glow dimly.
4. If the LEDs stay dim after the upload, press **RESET** or power-cycle the board.

### 1.3 Use the web controller

The web controller sends commands through an MQTT broker. To host it yourself, run EMQX in Docker on Linux and serve the controller files with Nginx. The commands below use a CentOS-style system with `yum`. [EMQX deployment guide](https://www.emqx.io/docs/zh/latest/deploy/install-docker.html) · [EMQX Vue 3 example](https://github.com/emqx/MQTT-Client-Examples/tree/master/mqtt-client-Vue3.js)

**1. Install Docker.**

```sh
# Install the required tools
yum install -y yum-utils device-mapper-persistent-data lvm2
# Add the Docker CE repository from the Tsinghua mirror
yum-config-manager --add-repo https://mirrors.tuna.tsinghua.edu.cn/docker-ce/linux/centos/docker-ce.repo
# Install Docker
yum install docker-ce docker-ce-cli containerd.io docker-compose-plugin
# Start Docker
systemctl start docker
# Check the Docker version
docker -v
```

**2. Install and start EMQX in Docker.**

```sh
# Pull the EMQX image
docker pull emqx/emqx:5.4.1
# Start EMQX
docker run -d --name emqx -p 1883:1883 -p 8083:8083 -p 8084:8084 -p 8883:8883 -p 18083:18083 emqx/emqx:5.4.1
# Open ports 1883, 8083, 8084, and 8883 on the server
```

**3. Install and start Nginx.**

```sh
yum install -y nginx
# Start Nginx
systemctl start nginx
```

**4. Deploy the web controller.** Upload `dist.zip` to `/home/emqx`. Extract it so that Nginx can find `/home/emqx/dist/index.html`. Add the `server` block below to your Nginx configuration and reload Nginx.

```text
# Install unzip
yum install -y unzip

# Create a directory for the web controller
cd /home
mkdir emqx

# Upload dist.zip to /home/emqx and change into that directory before extracting it

# Extract dist.zip
unzip /home/emqx/dist.zip

# Add this server block to your Nginx configuration
# Replace xxxx.xxx with your domain name
  server {
          listen      80;
          server_name xxxx.xxx;
          location / {
              client_max_body_size 200m;
              root   /home/emqx/dist;
              index  index.html index.htm;
          }
          error_page   500 502 503 504  /50x.html;
          location = /50x.html {
               root   html;
          }
      }

# Reload Nginx
 nginx -s reload
```

**5. Upload `ESP32_H5.ino` to the ESP32.** Open the sketch and set the MQTT broker address, topic, port, and any credentials for your installation.

```cpp
// MQTT Broker
const char *mqtt_broker = "YOUR_BROKER_IP_OR_HOSTNAME";
const char *topic = "YOUR_MQTT_TOPIC";
const char *mqtt_username = "";
const char *mqtt_password = "";
const int mqtt_port = 1883;
```

Upload the sketch and open the Arduino Serial Monitor. Send a test command from the web controller and watch for it in the serial log.

#### Use the author's hosted controller

If you're new to Linux or don't have a server, you can use the web controller and MQTT broker I set up for this project. Give your robot its own topic so its commands stay separate from other builders' commands. Replace `YOUR_BILIBILI_UID` with your own numeric Bilibili user ID.

```cpp
// Web controller: https://walle.werfamily.fun
// MQTT broker: t.werfamily.fun
// Use your own topic, in the form bili/YOUR_BILIBILI_UID

   // MQTT Broker
   const char *mqtt_broker = "t.werfamily.fun";
   const char *topic = "bili/YOUR_BILIBILI_UID";
   const char *mqtt_username = "";
   const char *mqtt_password = "";
   const int mqtt_port = 1883;
```

For a **self-hosted controller**, set the protocol, server address, and port for your installation as shown below.

![Connection settings for a self-hosted web controller](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/efdf7161-f577-4266-997a-1dca01034cc4.png)

For the **author's controller**, enter your own Bilibili UID in the topic field as shown below. Use the same UID in the ESP32 sketch.

![Topic field on the author's hosted controller](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/0599699b-9c46-49b0-a7fd-54446ab203cc.png)

#### Find your Bilibili UID

On a computer, look in the personal information section of your Bilibili profile.

![Finding the UID on a desktop Bilibili profile](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/88f4b033-444e-4e23-b451-67bfdcdbe401.png)

On a phone, follow the three screens below.

1. Open **My Profile** (我的主页).

![Bilibili mobile profile, step 1](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/18c02f95-9411-464b-acef-c22d6b431d11.png)

2. Open your **Space** (空间).

![Bilibili mobile profile, step 2](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/9ebab89c-2568-49b2-98fd-b8231f190fdf.png)

3. Open **Details** (详情) to find your UID.

![Bilibili mobile profile, step 3](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/065aa929-a2d2-4b6b-adc3-36daa4af7433.png)

## 2. Track motors

### 2.1 Drive the tracks with the L298N

Each track uses a 12 V, 107 rpm offset-shaft gearmotor. The L298N dual H-bridge drives both motors. The tables show what each motor does for a given set of input levels.

| IN1 | IN2 | ENA (motor A) | Motor A |
| --- | --- | --- | --- |
| 0 or 1 | 0 or 1 | 0 | Stop |
| 1 | 0 | 1 | Clockwise |
| 0 | 1 | 1 | Counterclockwise |
| 0 | 0 | 1 | Brake |
| 1 | 1 | 1 | Brake |

| IN3 | IN4 | Enable (motor B) | Motor B |
| --- | --- | --- | --- |
| 0 or 1 | 0 or 1 | 0 | Stop |
| 1 | 0 | 1 | Clockwise |
| 0 | 1 | 1 | Counterclockwise |
| 0 | 0 | 1 | Brake |
| 1 | 1 | 1 | Brake |

This build runs the motors at full speed. Leave the enable jumpers fitted on both channels. Both tracks running forward move the robot forward. Reversing both tracks moves it backward. Running them in opposite directions turns the robot in place.

| IN1 | IN2 | IN3 | IN4 | Motion |
| --- | --- | --- | --- | --- |
| 1 | 1 | 1 | 1 | Stop |
| 0 | 0 | 0 | 0 | Stop |
| 1 | 0 | 1 | 0 | Forward |
| 0 | 1 | 0 | 1 | Reverse |
| 1 | 0 | 0 | 1 | Turn right |
| 0 | 1 | 1 | 0 | Turn left |

### 2.2 Wiring

Connect the 12 V side of the DC–DC converter to the 12 V input on the L298N. The first diagram shows the four motor-driver inputs. The second shows the serial connection between the ESP32-C3 and the Uno.

```text
L298N module                          Arduino Uno
  VN1     --------------------------      6
  VN2     --------------------------      7
  VN3     --------------------------      8
  VN4     --------------------------      9
```

```text
ESP32-C3                              Arduino Uno
   GND    --------------------------     GND
   5V     --------------------------      5V
   IO00   --------------------------      TX
   IO01   --------------------------      RX
```

### 2.3 Arduino Uno track-motor sketch

[Download the Arduino Uno sketch from Baidu Netdisk](https://pan.baidu.com/s/1HNKWE4Z2C2nG0kT3WxBQWA?pwd=zm6l)

```cpp
/**
 * @author     李不胖谁胖 (Bilibili)
 * @version    1.0.0
 * @date       2024-01-14
 */
// Move forward
void handleForward(){
  digitalWrite(6, HIGH);
  digitalWrite(7, LOW);
  digitalWrite(8, HIGH);
  digitalWrite(9, LOW);
}

// Reverse
void handleFallback(){
  digitalWrite(6, LOW);
  digitalWrite(7, HIGH);
  digitalWrite(8, LOW);
  digitalWrite(9, HIGH);
}

// Turn left
void handleTurnLeft(){
  digitalWrite(6, HIGH);
  digitalWrite(7, LOW);
  digitalWrite(8, LOW);
  digitalWrite(9, HIGH);
}

// Turn right
void handleTurnRight(){
  digitalWrite(6, LOW);
  digitalWrite(7, HIGH);
  digitalWrite(8, HIGH);
  digitalWrite(9, LOW);
}

// Stop
void handleStop(){
  digitalWrite(6, HIGH);
  digitalWrite(7, HIGH);
  digitalWrite(8, HIGH);
  digitalWrite(9, HIGH);
}

// Handle a movement command
void handleMotorAction(char commend){
  if(commend == '\n' || commend == '\r'){
    return;
  }
  Serial.print("commend:");
  Serial.print(commend);
  Serial.println();

  switch (commend){
    case 'w':
        // Forward command
        handleForward();
        break;
    case 's':
        // Reverse command
        handleFallback();
        break;
    case 'a':
        // Turn left
        handleTurnLeft();
        break;
    case 'd':
        // Turn right
        handleTurnRight();
        break;
    case 'q':
        // Stop command
        handleStop();
        break;
    default:
        // Ignore unrecognized commands
        break;
  }
}

void setup() {
  // put your setup code here, to run once:
  // Initialize the serial port
  Serial.begin(115200);
  // Configure pins 6, 7, 8, and 9
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  // Start with the tracks stopped by setting all four motor inputs HIGH
  digitalWrite(6, HIGH);
  digitalWrite(7, HIGH);
  digitalWrite(8, HIGH);
  digitalWrite(9, HIGH);
}

void loop() {
  // put your main code here, to run repeatedly:
  // Read incoming serial commands and move the robot accordingly
  if (Serial.available() > 0) {
    char commend =  Serial.read();
     handleMotorAction(commend);
  }
}
```

### ESP32-C3 sketch for the web controller

I recommend this version because the connection was stable in my build. Set the Wi-Fi name, password, and MQTT topic for your robot before uploading. [Download the web-controller sketch from Baidu Netdisk](https://pan.baidu.com/s/1HEGymdvOeyf_LJFmb-WZXg?pwd=qh1i)

```cpp
/**
 * @author     李不胖谁胖 (Bilibili)
 * @version    1.0.0
 * @date       2024-01-14
 */
#include <WiFi.h>
#include <PubSubClient.h>
#include <SoftwareSerial.h>
#include <ArduinoJson.h>  // JSON parser
#include <string.h>
SoftwareSerial uart1(6,7);//RX=6,TX=7
// WiFi
const char *ssid = "YOUR_WIFI_SSID"; // Enter your WiFi name
const char *password = "YOUR_WIFI_PASSWORD";  // Enter WiFi password

// MQTT Broker
const char *mqtt_broker = "t.werfamily.fun";
const char *topic = "bili/YOUR_BILIBILI_UID";
const char *mqtt_username = "";
const char *mqtt_password = "";
const int mqtt_port = 1883;
// Onboard LED pins on the LuatOS ESP32-C3
const int board_led_left = 12;
const int board_led_right = 13;
WiFiClient espClient;
PubSubClient client(espClient);

void setup() {
 // Initialize the serial port
 Serial.begin(115200);
 uart1.begin(115200);
 Serial1.begin(115200, SERIAL_8N1, 0, 1);
 pinMode(board_led_left, OUTPUT);
 pinMode(board_led_right, OUTPUT);
 digitalWrite(board_led_left, HIGH);
 digitalWrite(board_led_right, LOW);
 pinMode(10, OUTPUT);
 digitalWrite(10, LOW);
 // Connect to Wi-Fi
 WiFi.begin(ssid, password);
 while (WiFi.status() != WL_CONNECTED) {
     delay(500);
     Serial.println("Connecting to WiFi..");
 }
 Serial.println("Connected to the WiFi network");
 // Connect to the MQTT broker
 client.setServer(mqtt_broker, mqtt_port);
 client.setCallback(callback);
 while (!client.connected()) {
     String client_id = "esp32-client-";
     client_id += String(WiFi.macAddress());
     Serial.printf("The client %s connects to the public mqtt broker\n", client_id.c_str());
     if (client.connect(client_id.c_str(), mqtt_username, mqtt_password)) {
         Serial.println("Connected to the MQTT broker");
     } else {
         Serial.print("MQTT broker connection failed. State: ");
         Serial.print(client.state());
         delay(2000);
     }
 }
 // Publish a message
 client.publish(topic, "Hi EMQX I'm ESP32");
 // Subscribe to the command topic
 client.subscribe(topic);
}

// Alternate the onboard LEDs
void setLed() {
  int currentLevelLeft = digitalRead(board_led_left);
  int currentLevelRight = digitalRead(board_led_right);
  if (currentLevelLeft == LOW) {
    digitalWrite(board_led_left, HIGH);
  }
  if (currentLevelLeft == HIGH) {
    digitalWrite(board_led_left, LOW);
  }
  if (currentLevelRight == LOW) {
    digitalWrite(board_led_right, HIGH);
  }
  if (currentLevelRight == HIGH) {
    digitalWrite(board_led_right, LOW);
  }
}

// Control WALL-E's red eye light
void handlerRedLed(String msg) {
  String ledLow = "0";
  String ledHigh = "1";
  if (ledHigh == msg) {
    digitalWrite(10, HIGH);
  }
  if (ledLow == msg) {
    digitalWrite(10, LOW);
  }
}

// MQTT message callback
void callback(char *topic, byte *payload, unsigned int length) {
  Serial.print("Message arrived in topic: ");
  Serial.println(topic);
  Serial.print("Message:");
  String msg = "";
  for (int i = 0; i < length; i++) {
    msg.concat((char)payload[i]);
  }
  Serial.println(msg);
  // Parse the JSON message
  char *msgBody;                                               // Declare a pointer to the message buffer
  int len = msg.length();                                      // Get the message length
  msgBody = new char[len + 1];                                 // Allocate space for the message and its null terminator
  strcpy(msgBody, msg.c_str());                                // Copy the message into the character buffer
  const size_t capacity = JSON_OBJECT_SIZE(1) + 60;            // Adjust the capacity to suit the JSON structure
  StaticJsonDocument<256> doc;                                 // Create a 256-byte JSON document
  DeserializationError error = deserializeJson(doc, msgBody);  // Deserialize the message into the document
  if (error) {
    Serial.print("deserializeJson() failed with code ");
    Serial.println(error.c_str());
    return;
  }
  String commend = doc["commend"];  // Read the command field
  String value = doc["value"];      // Read the value field
  Serial.print("Command: ");
  Serial.println(commend);
  Serial.print("Value: ");
  Serial.println(value);
  // Control WALL-E's red eye light
  handlerRedLed(commend);
  // Forward the command to the Arduino Uno
  Serial1.println(commend);
  // Alternate the onboard LEDs
  setLed();
}

void loop() {
  client.loop();
  // Forward commands from the voice module to the Arduino Uno
  if(uart1.available()>0){
    char commend = uart1.read();
    Serial1.println(commend);
  }
}
```

### ESP32-C3 sketch for Blinker

The Blinker connection can be intermittent. Set the device key and Wi-Fi credentials for your robot before uploading. [Download the Blinker sketch from Baidu Netdisk](https://pan.baidu.com/s/1OK_kX1OvmjliplcLMSUIGQ?pwd=e1in)

```cpp
/**
 * @author     李不胖谁胖 (Bilibili)
 * @version    1.0.0
 * @date       2024-01-14
 *
 * How to use this sketch
 * 1. Install the Blinker library.
 *    In the Arduino IDE, open Sketch > Include Library > Manage Libraries and search for Blinker.
 * 2. Upload the sketch to the LuatOS ESP32-C3.
 */
#define BLINKER_WIFI
#include <Blinker.h>
#include <SoftwareSerial.h>
// Temperature sensor
#include "DHT.h"
#define DHTTYPE DHT11   // DHT 11
#define DHTPIN 4  // Temperature sensor data pin
DHT dht(DHTPIN, DHTTYPE);
// Software serial RX and TX for the voice module
SoftwareSerial asrProSerial(4, 5);
// Blinker device key
char auth[] = "YOUR_BLINKER_DEVICE_KEY";
// Wi-Fi network name
char ssid[] = "YOUR_WIFI_SSID";
// Wi-Fi password
char pswd[] = "YOUR_WIFI_PASSWORD";

// Onboard LED pins on the LuatOS ESP32-C3
const int board_led_left = 12;
const int board_led_right = 13;

// Create the dashboard widgets
BlinkerButton Button1("btn-abc");
// Move forward
BlinkerButton Button_GO("btn-go");
// Reverse
BlinkerButton Button_BACK("btn-back");
// Turn left
BlinkerButton Button_LEFT("btn-left");
// Turn right
BlinkerButton Button_RIGHT("btn-right");
// Stop
BlinkerButton Button_STOP("btn-stop");
// Raise the left arm
BlinkerButton Button_LEFT_HAND_UP("btn-left-hand-up");
// Lower the left arm
BlinkerButton Button_LEFT_HAND_DOWN("btn-left-hand-down");
// Raise the right arm
BlinkerButton Button_RIGHT_HAND_UP("btn-right-hand-up");
// Lower the right arm
BlinkerButton Button_RIGHT_HAND_DOWN("btn-right-hand-down");
// Raise the neck
BlinkerButton Button_NICK_UP("btn-nick-up");
// Lower the neck
BlinkerButton Button_NICK_DOWN("btn-nick-down");
// Tilt the head up
BlinkerButton Button_HEAD_UP("btn-head-up");
// Tilt the head down
BlinkerButton Button_HEAD_DOWN("btn-head-down");
// Turn the head left
BlinkerButton Button_HEAD_LEFT("btn-head-left");
// Turn the head right
BlinkerButton Button_HEAD_RIGHT("btn-head-right");
// Temperature
BlinkerButton Button_TEM("btn-tem");
// Eye laser
BlinkerButton Button_LED("btn-led");
// Motion sequence 1
BlinkerButton Button_ACT1("btn-act1");
// Reset the joints
BlinkerButton Button_RESET("btn-reset");

// Handle the Forward button
void button_go_callback(const String & state)
{
  if (state=="tap") {
    Button_GO.print("Forward");
    Serial1.println('w');
    delay(100);
  }
  if(state=="pressup"){
    Button_GO.print("Forward motion ended");
    Serial1.println('q');
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// Handle the Reverse button
void button_back_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("s");
    delay(100);
    Button_BACK.print("Reverse");
  }
  if(state=="pressup"){
    Serial1.println("q");
    Button_BACK.print("Reverse motion ended");
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// Handle the Turn Left button
void button_left_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("a");
    Serial.println("a");
    Button_LEFT.print("Turn left");
  }
  if(state=="pressup"){
    Serial1.println("q");
    Serial.println("q");
    Button_LEFT.print("Left turn ended");
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// Handle the Turn Right button
void button_right_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("d");
    Serial.println("d");
    Button_RIGHT.print("Turn right");
  }
  if(state=="pressup"){
    Serial1.println("q");
    Serial.println("q");
    Button_RIGHT.print("Right turn ended");
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}


// Handle the Stop button
void button_stop_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("q");
    Serial.println("q");
    Button_STOP.print("Stop");
  }
  if(state=="pressup"){
    Serial1.println("q");
    Serial.println("q");
    Button_STOP.print("Stop");
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}


// Handle the Raise Neck button
void button_nick_up_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("k");
    Serial.println("k");
    Button_NICK_UP.print("Raise neck");
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// Handle the Lower Neck button
void button_nick_down_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("i");
    Serial.println("i");
    Button_NICK_DOWN.print("Lower neck");
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// Handle the Turn Head Left button
void button_head_left_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("j");
    Serial.println("j");
    Button_HEAD_LEFT.print("Turn head left");
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// Handle the Turn Head Right button
void button_head_right_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("l");
    Serial.println("l");
    Button_HEAD_RIGHT.print("Turn head right");
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// Handle the Raise Right Arm button
void button_right_hand_up_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("y");
    Serial.println("y");
    Button_RIGHT_HAND_UP.print("Raise right arm");
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// Handle the Lower Right Arm button
void button_right_hand_down_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("h");
    Serial.println("h");
    Button_RIGHT_HAND_DOWN.print("Lower right arm");
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// Handle the Raise Left Arm button
void button_left_hand_up_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("t");
    Serial.println("t");
    Button_LEFT_HAND_UP.print("Raise left arm");
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// Handle the Lower Left Arm button
void button_left_hand_down_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("g");
    Serial.println("g");
    Button_LEFT_HAND_DOWN.print("Lower left arm");
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// Handle the Tilt Head Up button
void button_head_up_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("r");
    Serial.println("r");
    Button_HEAD_UP.print("Tilt head up");
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// Handle the Tilt Head Down button
void button_head_down_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("f");
    Serial.println("f");
    Button_LEFT_HAND_DOWN.print("Tilt head down");
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// Handle the Motion Sequence 1 button
void button_act1_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("2");
    Serial.println("2");
    Button_LEFT_HAND_DOWN.print("Motion sequence 1");
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// Handle the Reset button
void button_reset_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("3");
    Serial.println("3");
    Button_LEFT_HAND_DOWN.print("Reset");
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// Handle the Temperature button
void button_tem_callback(const String & state)
{
  if (state=="tap") {
    // Display the temperature
    float h = dht.readHumidity();
    // Read temperature as Celsius (the default)
    float t = dht.readTemperature();
    String str1 = String(t, 1);
    String wendu = "Temperature: ";
    wendu.concat(str1);
    String str2 = String(h, 1);
    String shidu = "Humidity: ";
    shidu.concat(str2);
    wendu.concat("\n");
    wendu.concat(shidu);
    Button_TEM.print(wendu);
  }
  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// Handle the Eye Laser button
void button_led_callback(const String & state)
{
  int currentLedLevel = digitalRead(10);
  if (state=="tap") {
    if(currentLedLevel == HIGH){
      digitalWrite(10, LOW);
      Serial.println("Laser off");
      Button_LED.print("Laser off");
    }
    if(currentLedLevel == LOW){
      digitalWrite(10, HIGH);
      Serial.println("Laser on");
      Button_LED.print("Laser on");
    }
  }

  // Alternate the onboard LEDs
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// Alternate the onboard LEDs to show that a command arrived
void setLed() {
  int currentLevelLeft = digitalRead(board_led_left);
  int currentLevelRight = digitalRead(board_led_right);
  if (currentLevelLeft == LOW) {
    digitalWrite(board_led_left, HIGH);
  }
  if (currentLevelLeft == HIGH) {
    digitalWrite(board_led_left, LOW);
  }
  if (currentLevelRight == LOW) {
    digitalWrite(board_led_right, HIGH);
  }
  if (currentLevelRight == HIGH) {
    digitalWrite(board_led_right, LOW);
  }
  delay(1000);
}

// Initialize the onboard LEDs
void initLed(){
    pinMode(board_led_left, OUTPUT);
    pinMode(board_led_right, OUTPUT);
    digitalWrite(board_led_left, HIGH);
    digitalWrite(board_led_right, LOW);
}

void setup()
{
    Serial.begin(115200);
    // Initialize serial port 1 for the Arduino Uno
    Serial1.begin(115200, SERIAL_8N1, 0, 1);
    // Initialize the software serial port for commands from the voice module
    asrProSerial.begin(115200);
    // Initialize the temperature sensor
    dht.begin();
    // Configure the LED output
    pinMode(LED_BUILTIN, OUTPUT);
    digitalWrite(LED_BUILTIN, HIGH);
   // Initialize the laser control pin
    pinMode(10, OUTPUT);
    digitalWrite(10, LOW);
    // Initialize Blinker
    Blinker.begin(auth, ssid, pswd);
    // Register the dashboard buttons
    // Forward, reverse, left, and right
    Button_GO.attach(button_go_callback);
    Button_BACK.attach(button_back_callback);
    Button_LEFT.attach(button_left_callback);
    Button_RIGHT.attach(button_right_callback);
    // Stop
    Button_STOP.attach(button_stop_callback);
    // Raise the neck
    Button_NICK_UP.attach(button_nick_up_callback);
    // Raise the neck
    Button_NICK_DOWN.attach(button_nick_down_callback);
    // Turn the head left
    Button_HEAD_LEFT.attach(button_head_left_callback);
    // Turn the head right
    Button_HEAD_RIGHT.attach(button_head_right_callback);
    // Tilt the head up
    Button_HEAD_UP.attach(button_head_up_callback);
    // Tilt the head down
    Button_HEAD_DOWN.attach(button_head_down_callback);
    // Temperature
    Button_TEM.attach(button_tem_callback);
    // Eye laser
    Button_LED.attach(button_led_callback);
    // Motion sequence 1
    Button_ACT1.attach(button_act1_callback);
    // Reset the joints
    Button_RESET.attach(button_reset_callback);
    // Initialize the onboard LEDs on pins 12 and 13
    initLed();
    BLINKER_DEBUG.stream(Serial);
}

void loop() {
    Blinker.run();
    // Check for a command from the voice recognition module
    if(asrProSerial.available() > 0) {
     // Read the command and forward it to the Arduino Uno
     char commend =  asrProSerial.read();
     Serial1.println(commend);
  }
}
```

## 3. Servo control

The PCA9685 16-channel board drives the servos. Connect it to the Uno as shown below.

```text
PCA9685 servo driver                  Arduino Uno
  GND     --------------------------      GND
  SCL     --------------------------      A5
  SDA     --------------------------      A4
  VCC     --------------------------      5V
```

Install **Adafruit PWM Servo Driver Library** in the Arduino IDE before uploading the following Uno sketch. [Download the servo sketch from Baidu Netdisk](https://pan.baidu.com/s/1U4rW1MrFWgN5JhVQwd_Qtg?pwd=rghc)

```cpp
/**
 * @author     李不胖谁胖 (Bilibili)
 * @version    1.0.0
 * @date       2024-01-20
 */
#include <Adafruit_PWMServoDriver.h>
// Servo shield controller class - assumes default address 0x40
Adafruit_PWMServoDriver pwm = Adafruit_PWMServoDriver();
// Tilt the head
double servo_0_min_angle = 0;
double servo_0_max_angle = 120;
double servo_0_current_angle = 0;

// Turn the head
double servo_1_min_angle = 45;
double servo_1_max_angle = 165;
double servo_1_current_angle = 105;

// Tilt the neck
double servo_2_min_angle = 0;
double servo_2_max_angle = 50;
double servo_2_current_angle = 0;

// Move the left arm
double servo_5_min_angle = 20;
double servo_5_max_angle = 100;
double servo_5_current_angle = 100;

// Move the right arm
double servo_7_min_angle = 100;
double servo_7_max_angle = 180;
double servo_7_current_angle = 100;

// Move forward
void handleForward(){
  digitalWrite(6, HIGH);
  digitalWrite(7, LOW);
  digitalWrite(8, HIGH);
  digitalWrite(9, LOW);
}

// Reverse
void handleFallback(){
  digitalWrite(6, LOW);
  digitalWrite(7, HIGH);
  digitalWrite(8, LOW);
  digitalWrite(9, HIGH);
}

// Turn left
void handleTurnLeft(){
  digitalWrite(6, HIGH);
  digitalWrite(7, LOW);
  digitalWrite(8, LOW);
  digitalWrite(9, HIGH);
}

// Turn right
void handleTurnRight(){
  digitalWrite(6, LOW);
  digitalWrite(7, HIGH);
  digitalWrite(8, HIGH);
  digitalWrite(9, LOW);
}

// Stop
void handleStop(){
  digitalWrite(6, HIGH);
  digitalWrite(7, HIGH);
  digitalWrite(8, HIGH);
  digitalWrite(9, HIGH);
}

// Move the servo
void slowSetServoPulse(uint8_t n, double step, double current, double min, double max) {
    double min_pulse = getServoPulse(min);
    double max_pulse = getServoPulse(max);
    double current_pulse = getServoPulse(current);
    double target_pulse = getServoPulse(current + step);
    Serial.print("min_pulse:");
    Serial.println(min_pulse);
    Serial.print("max_pulse:");
    Serial.println(max_pulse);
    Serial.print("target_pulse:");
    Serial.println(target_pulse);
    Serial.print("current_pulse:");
    Serial.println(current_pulse);
    if(current_pulse == target_pulse){
      Serial.println("current_pulse == target_pulse:");
       return;
    }

    if(target_pulse > max_pulse || target_pulse < min_pulse){
      Serial.println("outof_pulse:");
       return;
    }

    if(current_pulse > target_pulse){
      for(int pulseLength = (int)(current_pulse - 1); pulseLength >= target_pulse ; pulseLength--){
        pwm.setPWM(n, 0, pulseLength);
        //servo_1_current_angle = pulseLength;
        Serial.print("--current_pulse:");
        Serial.println(pulseLength);
        delay(6);
      }
    }
    if(current_pulse < target_pulse){
      for(int pulseLength = (int)(current_pulse + 1); pulseLength <= target_pulse ; pulseLength++){
        pwm.setPWM(n, 0, pulseLength);
        //servo_1_current_angle = pulseLength;
        Serial.print("++current_pulse:");
        Serial.println(pulseLength);
        delay(6);
      }
    }
       Serial.print("servo:");
       Serial.println(n);
       Serial.print("current_angle:");
    if(n==0){
      servo_0_current_angle += step;
       Serial.println(servo_0_current_angle);
    }
    if(n==1){
      servo_1_current_angle += step;
       Serial.println(servo_1_current_angle);
    }
    if(n==2){
      servo_2_current_angle += step;
       Serial.println(servo_2_current_angle);
    }
    if(n==5){
      servo_5_current_angle += step;
       Serial.println(servo_5_current_angle);
    }
    if(n==7){
      servo_7_current_angle += step;
       Serial.println(servo_7_current_angle);
    }
    delay(100);
}

 double getServoPulse(double angle) {
  double pulse = angle;
   pulse = pulse/90 + 0.5;
   double pulselength;
   pulselength = 1000000;   // 1,000,000 us per second
   pulselength /= 50;   // 50 Hz
   pulselength /= 4096;  // 12 bits of resolution
   pulse *= 1000;
   pulse /= pulselength;
   Serial.print("getServoPulse pulse:");
   Serial.println(pulse);
   return pulse;
 }

 // Set the angle of a 9 g servo
 void servo_9g_write(uint8_t n,int Angle)
 {
   double pulse = Angle;
   pulse = pulse/90 + 0.5;
   setServoPulse(n,pulse);// Map 0–180 degrees to a 0.5–2.5 ms pulse
 }

  void setServoPulse(uint8_t n, double pulse) {
   double pulselength;
   pulselength = 1000000;   // 1,000,000 us per second
   pulselength /= 50;   // 50 Hz
   pulselength /= 4096;  // 12 bits of resolution
   pulse *= 1000;
   pulse /= pulselength;
   Serial.print("pulse:");
   Serial.println(pulse);
   pwm.setPWM(n, 0, pulse);
 }

 void demoAction(){
 slowSetServoPulse(0, 90-servo_0_current_angle, servo_0_current_angle,servo_0_min_angle,servo_0_max_angle);
 slowSetServoPulse(1, 75-servo_1_current_angle, servo_1_current_angle,servo_1_min_angle,servo_1_max_angle);
 slowSetServoPulse(5, 50-servo_5_current_angle, servo_5_current_angle,servo_5_min_angle,servo_5_max_angle);
 slowSetServoPulse(7, 100-servo_7_current_angle, servo_7_current_angle,servo_7_min_angle,servo_7_max_angle);
 delay(1000);
 slowSetServoPulse(0, 0-servo_0_current_angle, servo_0_current_angle,servo_0_min_angle,servo_0_max_angle);
 slowSetServoPulse(1, 135-servo_1_current_angle, servo_1_current_angle,servo_1_min_angle,servo_1_max_angle);
 slowSetServoPulse(5, 100-servo_5_current_angle, servo_5_current_angle,servo_5_min_angle,servo_5_max_angle);
 slowSetServoPulse(7, 150-servo_7_current_angle, servo_7_current_angle,servo_7_min_angle,servo_7_max_angle);
 delay(2000);
 slowSetServoPulse(0, 90-servo_0_current_angle, servo_0_current_angle,servo_0_min_angle,servo_0_max_angle);
 slowSetServoPulse(1, 75-servo_1_current_angle, servo_1_current_angle,servo_1_min_angle,servo_1_max_angle);
 slowSetServoPulse(5, 50-servo_5_current_angle, servo_5_current_angle,servo_5_min_angle,servo_5_max_angle);
 slowSetServoPulse(7, 100-servo_7_current_angle, servo_7_current_angle,servo_7_min_angle,servo_7_max_angle);
 delay(1000);
 slowSetServoPulse(0, 0-servo_0_current_angle, servo_0_current_angle,servo_0_min_angle,servo_0_max_angle);
 slowSetServoPulse(1, 135-servo_1_current_angle, servo_1_current_angle,servo_1_min_angle,servo_1_max_angle);
 slowSetServoPulse(5, 100-servo_5_current_angle, servo_5_current_angle,servo_5_min_angle,servo_5_max_angle);
 slowSetServoPulse(7, 150-servo_7_current_angle, servo_7_current_angle,servo_7_min_angle,servo_7_max_angle);
 delay(2000);
}

// Handle a movement command
void handleMotorAction(char commend){
  if(commend == '\n' || commend == '\r'){
    return;
  }
  Serial.print("commend:");
  Serial.print(commend);
  Serial.println();

  switch (commend){
    case 'w':
      // Forward command
      handleForward();
        break;
    case 's':
      // Reverse command
      handleFallback();
        break;
    case 'a':
      // Turn left
      handleTurnLeft();
        break;
    case 'd':
      // Turn right
      handleTurnRight();
        break;
    case 'q':
      // Stop command
      handleStop();
        break;
    case 'k':
      // Raise the neck
      slowSetServoPulse(2, -25, servo_2_current_angle,servo_2_min_angle,servo_2_max_angle);
        break;
    case 'i':
      // Lower the neck
      slowSetServoPulse(2, 25, servo_2_current_angle,servo_2_min_angle,servo_2_max_angle);
        break;
    case 'j':
      // Turn the head left
      slowSetServoPulse(1, -30, servo_1_current_angle,servo_1_min_angle,servo_1_max_angle);
        break;
    case 'l':
      // Turn the head right
      slowSetServoPulse(1, 30, servo_1_current_angle,servo_1_min_angle,servo_1_max_angle);
        break;
    case 'r':
      // Tilt the head up
      slowSetServoPulse(0, 40, servo_0_current_angle,servo_0_min_angle,servo_0_max_angle);
        break;
    case 'f':
      // Tilt the head down
     slowSetServoPulse(0, -40, servo_0_current_angle,servo_0_min_angle,servo_0_max_angle);
        break;
    case 't':
      // Raise the left arm
      slowSetServoPulse(5, -20, servo_5_current_angle,servo_5_min_angle,servo_5_max_angle);
        break;
    case 'g':
      // Lower the left arm
      slowSetServoPulse(5, 20, servo_5_current_angle,servo_5_min_angle,servo_5_max_angle);
        break;
    case 'y':
      // Raise the right arm
      slowSetServoPulse(7, 20, servo_7_current_angle,servo_7_min_angle,servo_7_max_angle);
        break;
    case 'h':
      // Lower the right arm
      slowSetServoPulse(7, -20, servo_7_current_angle,servo_7_min_angle,servo_7_max_angle);
        break;
    case 'z':
      // Play track 4
      //myDFPlayer.playMp3Folder(4);
        break;
    case '1':
      // Play track 6
      //myDFPlayer.playMp3Folder(6);
        break;
    case '2':
      // Run motion sequence 1
      demoAction();
        break;
    case '3':
      // Reset to the starting position
      resetServo();
        break;
    default:
        // Ignore unrecognized commands
        break;
  }
}

void initMotor(){
  // Configure pins 6, 7, 8, and 9
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  // Start with the tracks stopped by setting all four motor inputs HIGH
  digitalWrite(6, HIGH);
  digitalWrite(7, HIGH);
  digitalWrite(8, HIGH);
  digitalWrite(9, HIGH);
}

// Reset the joints
void resetServo(){
  slowSetServoPulse(0, 0-servo_0_current_angle, servo_0_current_angle,servo_0_min_angle,servo_0_max_angle);
  slowSetServoPulse(1, 105-servo_1_current_angle, servo_1_current_angle,servo_1_min_angle,servo_1_max_angle);
  slowSetServoPulse(2, 0-servo_2_current_angle, servo_2_current_angle,servo_2_min_angle,servo_2_max_angle);
  slowSetServoPulse(5, 100-servo_5_current_angle, servo_5_current_angle,servo_5_min_angle,servo_5_max_angle);
  slowSetServoPulse(7, 100-servo_7_current_angle, servo_7_current_angle,servo_7_min_angle,servo_7_max_angle);
}
void servoSetUp(){
  servo_9g_write(0,0);// Tilt the head
  servo_9g_write(1,105);// Turn the head
  servo_9g_write(2,0);// Tilt the neck
  // servo_9g_write(3,0);// Move the right eye
  // servo_9g_write(4,0);// Move the left eye
  servo_9g_write(5,100);// Move the left arm
  servo_9g_write(7,100);// Move the right arm
}
void initServo(){
  // Communicate with servo shield (Analog servos run at ~60Hz)
	pwm.begin();
	pwm.setPWMFreq(50);
  servoSetUp();
}

void setup() {
  // put your setup code here, to run once:
  // Initialize the serial port
  Serial.begin(115200);
  initMotor();
  initServo();
  servoSetUp();
}

void loop() {
  // put your main code here, to run repeatedly:
  // Read incoming serial commands and move the robot accordingly
  if (Serial.available() > 0) {
    char commend =  Serial.read();
     handleMotorAction(commend);
  }
}
```

## 4. Optional modules

Remove the code for any modules you leave out of your build. The full sketches include all the optional modules. [Full ESP32-C3 sketch](https://pan.baidu.com/s/1AcRYgk3Fzj8J-DgBbBVwbA?pwd=453w) · [Full Arduino Uno sketch](https://pan.baidu.com/s/1WTP7OwrzfyabWFWJCDkhqA?pwd=w5f2)

Install Tianwen Block before working with the ASR PRO voice module. [Tianwen website](http://www.twen51.com/new/twen51/index.php) · [ASR PRO voice-module code](https://pan.baidu.com/s/1F9mbbMGzFKIO1RYE3TRoSA?pwd=ucwb)

### 4.1 ASR PRO voice control

```text
ASR PRO voice module                      ESP32-C3
  GND     --------------------------      GND
  5V      --------------------------      5V
  PB5     --------------------------      IO06
  PB6     --------------------------      IO07
```

### 4.2 DHT11 temperature and humidity sensor

Install **DHT sensor library** in the Arduino IDE.

```text
DHT11 sensor                              ESP32-C3
   +       --------------------------      3.3V
  OUT      --------------------------      IO04
  GND      --------------------------      GND
```

### 4.3 RC522 RFID reader

Install the **MFRC522** library. [Download the Arduino_NFC sketch](https://pan.baidu.com/s/1FvI96uUmDy-ZOgpB4U8FaA?pwd=wzwa)

```text
RC522 RFID reader                        Arduino Uno
  SDA     --------------------------      10
  SCA     --------------------------      13
  MOSI    --------------------------      11
  MISO    --------------------------      12
  GND     --------------------------      GND
  3.3V    --------------------------      3.3V
```

### 4.4 Mini MP3 Player

Install the **DFRobotDFPlayerMini** library and copy the music folder onto the SD card. [DFPlayer Mini documentation](https://wiki.dfrobot.com/DFPlayer_Mini_SKU_DFR0299) · [Music files](https://pan.baidu.com/s/15qRZ5JTXNoIE5nzJVDV0Vw?pwd=dmkf) · [Arduino_MP3 sketch](https://pan.baidu.com/s/1Si77ZYmtONfURM49FJ6aQw?pwd=dpfk)

![Mini MP3 Player module diagram](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/4914b2a4-c0db-440c-ace7-bd53e88707b7.png)

```text
                            Mini MP3 Player module                        Arduino Uno
                                  VCC      --------------------------      5V
                                  RX       --------------------------      2
                                  TX       --------------------------      3
                                  DAC_R    --------------------------    Unconnected
                                  DAC_1    --------------------------    Unconnected
Speaker lead 1  --------------    SPK_1
                                  GND      --------------------------      GND
Speaker lead 2  --------------    SPK_2
```

### 4.5 Red eye laser

```text
Red laser module                          ESP32-C3
   +       --------------------------      IO10
  GND      --------------------------      GND
```

## Troubleshooting

If WALL-E doesn't respond, trace one command through the three stages of the control link. The first diagram shows the stages. The second shows how the modules connect.

![The three stages of the control link](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/81ce8665-134e-4528-b9ca-a2116960c94c.png)

![Overall wiring diagram](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/84074bb4-8cf3-4a6d-a3c8-c5e5ad229085.png)

### The controls do nothing

1. Check that both the web controller and the ESP32 are connected to the MQTT broker.
2. **Web controller → broker.** Send a command. If the page receives the command back and displays it in its own log, this stage works.
3. **Broker → ESP32.** Send another command. Look for the matching entry in the ESP32 Serial Monitor and check that the onboard LEDs alternate.
4. **ESP32 → Uno.** Send a command and check that it appears in the Uno Serial Monitor.

### The ESP32 can't connect to the MQTT broker

1. Have you replaced the example MQTT topic with your own?
2. Have you entered your Wi-Fi network name and password in the sketch?

### Asking for help

Check the three stages above, then inspect the wiring to the module that's giving you trouble. Include the following details when you ask for help.

1. The version of the sketch on each board and a description of the problem.
2. A screenshot of the ESP32 serial log.
3. A screenshot of the Uno serial log.

This is my first written and video tutorial. If you spot a mistake or get stuck on a step, I'd appreciate the feedback. If the tutorial helped, a like, coin, and favorite on Bilibili would mean a lot. Thank you!

More videos are in the works, and I'll update the guide as they're released.
