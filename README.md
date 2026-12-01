瓦力机器人DIY

简体中文 | [English](README.en.md)

#### qq交流群：757384775
作者：B站up 李不胖谁胖，有详细视频教程，网站有AI的DIY助手

网站：https://werfamily.fun/posts/walle-diy/

#### 概述

![瓦力 WALL·E 机器人成品展示](images/walle/product-overview-studio-20261026.png)

简介：

​		相信童年看过《机器人瓦力》电影的小伙伴一定都想拥有一台属于自己的瓦力，本教程就DIY瓦力所需的物料和控制程序开始，带着大家一起DIY一个瓦力机器人。我想没有男孩子能抵抗的住这集成声、光、电、动的小机器人玩具吧，寒假带着娃做一个，把隔壁小孩馋哭  哈哈。

#### 网页遥控版固件（Uno + ESP32-C3）

下载仓库 ZIP 并解压，或克隆仓库。在 Arduino IDE 中分别打开下面两个工程，每块板烧录一份。

| 开发板 | 源码 | 作用 | 需要安装的 Arduino 库 |
| --- | --- | --- | --- |
| Arduino Uno R3 | [WalleUno.ino](firmware/WalleUno/WalleUno.ino) | 驱动 L298N 履带电机和 PCA9685 上的头、颈、手臂舵机 | Adafruit PWM Servo Driver Library 及其依赖 Adafruit BusIO |
| 合宙 ESP32-C3 | [ESP32_Motor_H5.ino](firmware/ESP32_Motor_H5/ESP32_Motor_H5.ino) | 接收网页 MQTT 指令，经串口转发给 Uno | PubSubClient、ArduinoJson、EspSoftwareSerial |

1. 在 ESP32-C3 工程目录内把 [secrets.example.h](firmware/ESP32_Motor_H5/secrets.example.h) 复制为 `secrets.h`。填入 Wi-Fi 名称、密码和自己的 `MQTT_TOPIC`。如果使用自建 MQTT 服务，也在这里填写服务器地址、端口和账号。
2. Uno 在 Arduino IDE 中选 **Arduino Uno**。合宙 ESP32-C3 选 **ESP32C3 Dev Module**，将 **Flash Mode** 设为 **DIO**。使用 CH343 转串口查看日志时，将 **USB CDC On Boot** 设为 **Disabled**。使用芯片原生 USB 时设为 **Enabled**。分别编译并上传。
3. 上传完成后，将 ESP32-C3 的 **GPIO1（TX）** 接 Uno 的 **D0（RX）**，两板共地。此版本只需单向传递指令，串口波特率为 **115200**。
4. 网页连接同一 MQTT 服务。使用作者的网页时，在 Topic 输入框填写你的 B 站 UID，固件中的完整主题为 `bili/你的UID`。首次联调可先架空履带，确认前进和停止都能响应。停止指令 `q` 会停车，启动演示 `2` 也会先停住履带。如果遥控在行驶中断线，履带仍会继续转动。

#### 物料清单(BOM)

| 序号 | 模块                           | 功能                       | 数量 | 参考价格（单价） | 参考价格（总价） | 备注                                        |
| ---- | ------------------------------ | -------------------------- | ---- | ---------------- | ---------------- | ------------------------------------------- |
| 1    | Arduino UNO R3开发板           | 主控芯片                   | 1    | 16.4             | 16.4             |                                             |
| 2    | ESP32 C3开发板                 | MQTT协议连接服务器         | 1    | 9.9              | 9.9              |                                             |
| 3    | L298N 双H桥点击驱动板          | 驱动履带电机               | 1    | 6.4              | 6.4              |                                             |
| 4    | PCA9685 16路舵机驱动板         | 舵机驱动                   | 1    | 12.5             | 12.5             |                                             |
| 5    | 随身WIFI                       | 提供WIFI                   | 1    | 15               | 15               |                                             |
| 6    | DC-DC 12V 转5V 直流降压模块    | 12V 转 5V供电              | 1    | 5.9              | 5.9              |                                             |
| 7    | 12V 370偏轴减速电机 107转/分钟 | 驱动履带                   | 2    | 15               | 30               | 注意要买偏轴的，不是中置的轴                |
| 8    | 18650电池盒(3节)               | 电池仓                     | 1    | 1.2              | 1.2              |                                             |
| 9    | 18650电池                      | 串联提供12V电源            | 3    | 8                | 24               |                                             |
| 10   | 18650充电器                    |                            | 1    | 10               | 10               |                                             |
| 11   | SG90 9g舵机                    | 驱动运动关节               | 7    | 3.79             | 26.53            |                                             |
| 12   | DC电源插头5.5mm（公头）        | 电池仓电源输出接头         | 2    | 0.3              | 0.6              |                                             |
| 13   | PETG-ECO 黑色                  | 打印履带、电机座           | 1    | 35               | 35               | 实际总用量大概1.2kg左右吧，毛估没有具体算过 |
| 14   | PETG-ECO 灰色                  | 打印瓦力头部               | 1    | 35               | 35               |                                             |
| 15   | PETG-ECO 卡特黄                | 打印瓦力身体               | 1    | 35               | 35               |                                             |
| 16   | ASR PRO语音模块（带喇叭）      | 语音识别                   | 1    | 28.9             | 28.9             | 语音控制（可选）                            |
| 17   | 1.3寸TFT彩屏                   | 天气时钟屏幕               | 1    | 12.9             | 12.9             | 天气时钟使用（可选）                        |
| 18   | ESP8266开发板                  | 天气时钟控制芯片           | 1    | 13.3             | 13.3             | 天气时钟使用（可选）                        |
| 19   | 5V 激光模块                    | 眼睛                       | 1    | 0.65             | 0.65             | 可选                                        |
| 20   | WIFI摄像头                     | 网络传输视频               | 1    | 20               | 20               | 可选                                        |
| 21   | Mini Mp3 Player                | 播放音乐                   | 1    | 3.8              | 3.8              | 可选                                        |
| 22   | MFRC-522 RFID模块              | NFC无线识别                | 1    | 3.9              | 3.9              | 可选                                        |
| 23   | DHT11温度传感器                | 测量温度                   | 1    | 2.5              | 2.5              | 可选                                        |
| 24   | 船型开关                       | 电源开关                   | 1    | 0.5              | 0.5              | 可选                                        |
| 25   | 3W 8R 喇叭                     | 播放音乐                   | 1    | 4.2              | 4.2              | 可选                                        |
| 26   | 1u2g云服务器                   | MQTT服务器、部署H5控制页面 | 1    | 69               | 69               | 可选                                        |
| 27   | 丙烯颜料(12种盒装)             | 瓦力上色                   | 1    | 1.8              | 1.8              | 可选                                        |
|      |                                |                            |      | 合计             | 424.88           |                                             |

> 如果只想完成基础功能，实现履带底盘的行进和关节运动的话硬件部分成本大概在160元，扩展的模块可根据自己需要选择性购买即可。

##### 一下是Diy必备的一些工具和常见的小物品就不算在内了

| 序号 |      工具&物品名称       |
| :--: | :----------------------: |
|  1   |         热熔胶枪         |
|  2   |          万用表          |
|  3   |          电烙铁          |
|  4   |          老虎钳          |
|  5   |       TF卡、读卡器       |
|  6   |          回形针          |
|  7   |       M3螺柱 螺母        |
|  8   |         502胶水          |
|  9   | 杜邦线（公对母、母对母） |



##### 使用或涉及的技术栈

1. Arduino IDE  开发环境

2. Element Plus + Vue3 + Vite + TypeScript  自建H5控制页面

3. Linux + Nginx + Docker + EMQX  后台服务器

   

#### 一、Web控制端

##### 1.1 Arduino IDE开发环境搭建

Arduino官网  https://www.arduino.cc/

Arduino中文社区 https://arduino.me/

1. 安装Arduino软件

   - 中文社区提供的安装教程 https://arduino.me/s/arduino-getting-started?aid=125

2. 添加开发板管理器   文件 -> 首选项 -> 其他开发板管理器地址 将如下链接填入

   > 一下是Arduino中文社区提供的index 会比github上下载的快些，github可能会遇到下载失败的情况

```json
http://arduino.me/packages/esp8266.json
https://arduino.me/packages/esp32.json
```

  3.安装Blinker库 在线安装失败 请尝试离线安装包 https://www.diandeng.tech/doc/getting-start-esp32-wifi

> Blinker 首页 https://www.diandeng.tech/home
>
> Blinker 的github仓库地址可以自行下载最新支持包 https://github.com/blinker-iot
>
> Blinker 官网提供的安装包 https://www.diandeng.tech/sdk/blinker-library-0.3.10230510.zip

  4.安装 ESP32、ESP8266 开发板库，直接点击分享的对应库的exe文件安装既可

  5.安装USB串口驱动，这个要看你所使用的开发板上下载芯片的型号，带 CH343 的合宙 ESP32-C3 需要安装 CH343 驱动，常见的是CH34X、CP21XX芯片等，文件里分享了这两种，如果没有的话请搜索你开发板的串口芯片型号，下载对应驱动后安装。

##### 1.2 使用Blinker App 作为控制端

1. 新建Blinker独立设备、复制设备秘钥替换代码中的Blinker设备秘钥。

   ```c++
   // Blinker设备秘钥
   char auth[] = "xxxxxxxx";
   ```

   

2. 更新Blinker App 瓦力设备的界面配置，使用如下代码进行替换。

> 瓦力界面配置代码：

```
{¨version¨¨2.0.0¨¨config¨{¨headerColor¨¨transparent¨¨headerStyle¨¨dark¨¨background¨{¨img¨¨assets/img/headerbg.jpg¨¨isFull¨«}}¨dashboard¨|{¨type¨¨tex¨¨t0¨¨blinker入门示例¨¨t1¨¨文本2¨¨bg¨Ë¨ico¨´´¨cols¨Í¨rows¨Ê¨key¨¨tex-272¨´x´É´y´É¨speech¨|÷¨lstyle¨Ê¨clr¨¨#FFF¨}{ßC¨btn¨ßJ¨fas fa-arrow-alt-down¨¨mode¨ÉßE¨后退¨ßGßHßIÉßKËßLËßM¨btn-back¨´x´Ì´y´¤FßPÉßQ¨#076EEF¨}{ßCßSßJ¨fas fa-arrow-alt-up¨ßUÉßE¨前进¨ßGßHßIÉßKËßLËßM¨btn-go¨´x´Ì´y´¤BßQßXßPÉ}{ßCßSßJ¨fal fa-power-off¨ßUÉßE¨急停¨ßGßHßIÉßKËßLËßM¨btn-stop¨´x´Ì´y´¤DßQ¨#EA0909¨ßPÉ}{ßCßSßJ¨fas fa-arrow-alt-right¨ßUÉßE¨向右¨ßGßHßIÉßKËßLËßM¨btn-right¨´x´Î´y´¤DßPÉßQßX}{ßCßSßJ¨fas fa-arrow-alt-left¨ßUÉßE¨向左¨ßGßHßIÉßKËßLËßM¨btn-left¨´x´Ê´y´¤DßQßXßPÉ}{ßCßSßJ¨fad fa-arrow-alt-circle-up¨ßUÉßE¨抬脖子¨ßGßHßIÉßKËßLËßM¨btn-nick-up¨´x´Ì´y´ÏßQ¨#FBA613¨}{ßCßSßJ¨fad fa-arrow-alt-circle-down¨ßUÉßE¨低脖子¨ßGßHßIÉßKËßLËßM¨btn-nick-down¨´x´Ì´y´ÑßQßoßPÉ}{ßCßSßJ¨fad fa-arrow-alt-up¨ßUÉßE¨左手上¨ßGßHßIÉßKËßLËßM¨btn-left-hand-up¨´x´É´y´ÒßQ¨#00A90C¨ßPÉ}{ßCßSßJßsßUÉßE¨右手上¨ßGßHßIÉßKËßLËßM¨btn-right-hand-up¨´x´Ï´y´ÒßQßv}{ßCßSßJ¨fad fa-arrow-alt-down¨ßUÉßE¨左手下¨ßGßHßIÉßKËßLËßM¨btn-left-hand-down¨´x´É´y´¤BßPÉßQßv}{ßCßSßJßyßUÉßE¨右手下¨ßGßHßIÉßKËßLËßM¨btn-right-hand-down¨´x´Ï´y´¤BßQßv}{ßCßSßJ¨fad fa-arrow-alt-circle-left¨ßUÉßE¨左转头¨ßGßHßIÉßKËßLËßM¨btn-head-left¨´x´Ê´y´ÐßQßo}{ßCßSßJ¨fad fa-arrow-alt-circle-right¨ßUÉßE¨右转头¨ßGßHßIÉßKËßLËßM¨btn-head-right¨´x´Î´y´ÐßPÉßQßo}{ßCßSßJßyßUÉßE´低头´ßGßHßIÉßKËßLËßM¨btn-head-down¨´x´Ì´y´ÍßQßoßPÉ}{ßCßSßJßsßUÉßE´抬头´ßGßHßIÉßKËßLËßM¨btn-head-up¨´x´Ì´y´ËßQßo}{ßCßSßJ¨fad fa-user-robot¨ßUÉßE¨动作1¨ßGßHßIÉßKËßLËßM¨btn-act1¨´x´É´y´ÎßQßXßPÉ}{ßCßSßJ¨fad fa-redo-alt¨ßUÉßE¨动作复位¨ßGßHßIÉßKËßLËßM¨btn-reset¨´x´Ï´y´ÎßPÉßQßX}{ßCßSßJ¨fad fa-lightbulb-on¨ßUÉßE´激光´ßGßHßIÉßKËßLËßM¨btn-led¨´x´É´y´ÌßPÉßQße}{ßCßSßJ¨fad fa-thermometer-three-quarters¨ßUÉßE´温度´ßGßHßIÉßKËßLËßM¨btn-tem¨´x´Ï´y´ÌßPÉßQßv}{ßC¨deb¨ßUÉßIÉßKÑßLÌßM¨debug¨´x´É´y´¤H}÷¨actions¨|¦¨cmd¨¦¨switch¨‡¨text¨‡´on´¨打开?name¨¨off¨¨关闭?name¨—÷¨triggers¨|{¨source¨ß1P¨source_zh¨¨开关状态¨¨state¨|´on´ß1S÷¨state_zh¨|´打开´´关闭´÷}÷´rt´|÷}

```

   3.烧写控制代码到ESP32 C3开发板

​	合宙ESP32 C3 开发板官方文档 https://wiki.luatos.com/chips/esp32c3/index.html

​	如果使用的开发板不是ESP32 C3 请自行替换引脚定义，否则编译可能会出现报错。

代码中需要替换以下内容

```c++
// Blinker设备秘钥
char auth[] = "xxxxxxxx";
// WIFI名称
char ssid[] = "xxxxxx";
// WIFI密码
char pswd[] = "xxxxx";
```

更改设备秘钥和wifi名称密码后，将ESP32_Blinker.ino 烧录到ESP32 C3开发板上



> 烧录之前请确保Arduino IDE已安装如下库：

```json
Blinker
DHT sensor library
Adafruit Unified Sensor
EspSoftwareSerial
```



> 使用合宙ESP32 C3 烧录程序有一下几点需要注意，否则可能会导致烧录失败：
>
> 1.Flash Mode选择 "DIO" 模式。
>
> 2. 通过 CH343 串口查看日志时，**USB CDC On Boot** 选 **Disabled**，通过 ESP32-C3 原生 USB 查看日志时选 **Enabled**。[乐鑫 USB CDC 说明](https://docs.espressif.com/projects/arduino-esp32/en/latest/tutorials/cdc_dfu_flash.html)
>
> 3.按住板载boot键上电进入下载模式，此时两个板载led微亮。
>
> 4.如果烧录完成，板载的灯没有亮起，还是微亮状态，请按下reset键重启，或者给开发板重新上电。



##### 1.3 使用自建H5页面作为控制端

- 本节需要在Linux环境下使用Docker安装EMQTX，并使用Nginx作为Web服务器部署瓦力的H5控制页面。
- EMQX官方文档：https://www.emqx.io/docs/zh/latest/deploy/install-docker.html
- EMQX Vue3示例：https://github.com/emqx/MQTT-Client-Examples/tree/master/mqtt-client-Vue3.js



1.安装Docker

```shell
#安装相关工具
yum install -y yum-utils device-mapper-persistent-data lvm2
#配置清华yum源
yum-config-manager --add-repo https://mirrors.tuna.tsinghua.edu.cn/docker-ce/linux/centos/docker-ce.repo
#安装Docker
yum install docker-ce docker-ce-cli containerd.io docker-compose-plugin
#启动Docker
systemctl start docker
#查看Docker版本号
docker -v
```

2.Docker安装 EMQX

```shell
#拉取镜像
docker pull emqx/emqx:5.4.1
#启动EMQX
docker run -d --name emqx -p 1883:1883 -p 8083:8083 -p 8084:8084 -p 8883:8883 -p 18083:18083 emqx/emqx:5.4.1
#开启服务器的1883、8083、8084、8883端口
```

3.安装Nginx

```shell
yum install -y nginx
#启动 nginx
systemctl start nginx
```

 4.部署H5控制页面

```shell
#安装unzip
yum install -y unzip
   
#新建文件夹用于存放H5页面
cd /home
mkdir emqx
   
#上传dist.zip到 /home/emqx文件夹中
   
#解压dist.zip
unzip /home/emqx/dist.zip
   
#Nginx增加如下配置
#域名 xxxx.xxx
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
   
#6.重启Nginx
 nginx -s reload

```



5. 用 Arduino IDE 打开 [ESP32-C3 网页遥控源码](firmware/ESP32_Motor_H5/ESP32_Motor_H5.ino)。按上方「网页遥控版固件」说明准备 `secrets.h`，在其中填写 Wi-Fi 和 MQTT 配置，上传至 ESP32-C3。打开串口监视器，波特率设为 115200。

如果使用自建服务，在网页上选择对应的协议、主机和端口，与固件订阅同一个 MQTT 主题。也可以使用[作者的网页控制器](https://walle.werfamily.fun)，固件的 MQTT 主机为 `t.werfamily.fun`，端口为 `1883`。使用自己的 `bili/UID` 主题，以免与其他机器人的指令混在一起。用网页发送一条指令，在串口监视器中查看是否收到。

自己搭建：需要替换如下，协议、服务器地址、端口

![](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/efdf7161-f577-4266-997a-1dca01034cc4.png)



使用我搭建好的：topic请输入自己的B站UID

![](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/0599699b-9c46-49b0-a7fd-54446ab203cc.png)



为了防止小伙伴订阅的主题重复冲突，所以使用时务必要将UID替换为自己的B站UID

> B站UID查看的方法为 进入"我的主页"  ->  点击空间  -> 点击详情

#### 如何获取UID?

##### 电脑浏览器查看自己的UID 在个人资料中

![](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/88f4b033-444e-4e23-b451-67bfdcdbe401.png)

##### 手机端查看自己的UID

第一步

![](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/18c02f95-9411-464b-acef-c22d6b431d11.png)

第二步

![](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/9ebab89c-2568-49b2-98fd-b8231f190fdf.png)



第三步

![](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/065aa929-a2d2-4b6b-adc3-36daa4af7433.png)



### 二、履带电机控制

##### 2.1 履带电机使用的是12V偏轴107转/分钟的减速电机，电机驱动使用的是双H桥L298N驱动板

L298N资料：

| IN1  | IN2  | ENA（A） | 电机A状态 |
| ---- | ---- | -------- | --------- |
| 0或1 | 0或1 | 0        | 停止      |
| 1    | 0    | 1        | 顺时针    |
| 0    | 1    | 1        | 逆时针    |
| 0    | 0    | 1        | 制动      |
| 1    | 1    | 1        | 制动      |

| IN3  | IN4  | ENA（B） | 电机B状态 |
| ---- | ---- | -------- | --------- |
| 0或1 | 0或1 | 0        | 停止      |
| 1    | 0    | 1        | 顺时针    |
| 0    | 1    | 1        | 逆时针    |
| 0    | 0    | 1        | 制动      |
| 1    | 1    | 1        | 制动      |

这里我们不使用PWM调速，ENA(A) ENA(B)默认短接就是最大转速。

控制方式：两个履带电机正转为前进，都反转为后退，一正转一反转为转向。

| IN1  | IN2  | IN3  | IN4  | 行进状态 |
| ---- | ---- | ---- | ---- | -------- |
| 1    | 1    | 1    | 1    | 停止     |
| 0    | 0    | 0    | 0    | 停止     |
| 1    | 0    | 1    | 0    | 前进     |
| 0    | 1    | 0    | 1    | 后退     |
| 1    | 0    | 0    | 1    | 右转     |
| 0    | 1    | 1    | 0    | 左转     |

##### 2.2 电路连接：

DC12V降压模块的12V 连接 L298N 的12V输入来给L298N供电。

```c++
L298N模块                           Arduino UNO开发板

  VN1     --------------------------      6

  VN2     --------------------------      7

  VN3     --------------------------      8

  VN4     --------------------------      9

```



```c++
ESP32 C3开发板                      Arduino UNO开发板

   GND    --------------------------     GND

   5V     --------------------------      5V

   IO00 (RX)    网页遥控版无需连接

   IO01 (TX) ----------------------->    D0 (RX)

```



##### 2.3 Arduino UNO代码

百度网盘链接：https://pan.baidu.com/s/1HNKWE4Z2C2nG0kT3WxBQWA?pwd=zm6l

```c++
/**
 * @author     B站 李不胖谁胖
 * @version    1.0.0
 * @date       2024-01-14
 */
// 前进
void handleForward(){
  digitalWrite(6, HIGH);
  digitalWrite(7, LOW);
  digitalWrite(8, HIGH);
  digitalWrite(9, LOW);
}

// 后退
void handleFallback(){
  digitalWrite(6, LOW);
  digitalWrite(7, HIGH);
  digitalWrite(8, LOW);
  digitalWrite(9, HIGH);
}

// 左转
void handleTurnLeft(){
  digitalWrite(6, HIGH);
  digitalWrite(7, LOW);
  digitalWrite(8, LOW);
  digitalWrite(9, HIGH);
}

// 右转
void handleTurnRight(){
  digitalWrite(6, LOW);
  digitalWrite(7, HIGH);
  digitalWrite(8, HIGH);
  digitalWrite(9, LOW);
}

// 停止
void handleStop(){
  digitalWrite(6, HIGH);
  digitalWrite(7, HIGH);
  digitalWrite(8, HIGH);
  digitalWrite(9, HIGH);
}

// 处理动作
void handleMotorAction(char commend){
  if(commend == '\n' || commend == '\r'){
    return;
  }
  Serial.print("commend:");
  Serial.print(commend);
  Serial.println();

  switch (commend){
    case 'w':
        // 如果指令为前进
        handleForward();
        break;
    case 's':
        // 如果指令为后退
        handleFallback();
        break;
    case 'a':
        // 如果指令为左转
        handleTurnLeft();
        break;
    case 'd':
        // 如果指令为右转
        handleTurnRight();
        break;
    case 'q':
        // 如果指令为停止
        handleStop();
        break;
    default:
        // 如果不匹配任何指令 不进行操作
        break;
  }
}

void setup() {
  // put your setup code here, to run once:
  // 初始化串口
  Serial.begin(115200);
  // 定义6、7、8、9引脚模式
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(8, OUTPUT);
  pinMode(9, OUTPUT);
  // 初始化时履带为停止状态 所以给6、7、8、9引脚输出高电平
  digitalWrite(6, HIGH);
  digitalWrite(7, HIGH);
  digitalWrite(8, HIGH);
  digitalWrite(9, HIGH);
}

void loop() {
  // put your main code here, to run repeatedly:
  // 如果串口接收到了控制指令则读取指令并做出相应的动作
  if (Serial.available() > 0) {
    char commend =  Serial.read();
     handleMotorAction(commend);
  }
}

```



#### H5页面控制方式的ESP32 C3代码

[打开 ESP32-C3 网页遥控源码](firmware/ESP32_Motor_H5/ESP32_Motor_H5.ino)。这个工程接收网页指令，兼容 `command` 和旧版 `commend` 两种字段，并在 MQTT 重连后重新订阅主题。对应的 [Uno 主控源码](firmware/WalleUno/WalleUno.ino) 负责执行履带和关节动作。

[旧版示例（百度网盘）](https://pan.baidu.com/s/1HEGymdvOeyf_LJFmb-WZXg?pwd=qh1i)

#### Blinker控制方式的ESP32 C3代码（连接可能不稳定）

百度网盘链接：https://pan.baidu.com/s/1OK_kX1OvmjliplcLMSUIGQ?pwd=e1in

```c++
/**
 * @author     B站 李不胖谁胖
 * @version    1.0.0
 * @date       2024-01-14
 *
 * 如何使用:
 * 1. 安装Blinker库
 *    a. 在Arduino IDE中 点击项目->导入库->管理库 搜索Blinker
 * 2. 上传代码至 合宙ESP32 C3
 */
#define BLINKER_WIFI
#include <Blinker.h>
#include <SoftwareSerial.h>
// 温度模块
#include "DHT.h"
#define DHTTYPE DHT11   // DHT 11
#define DHTPIN 4  // 温度模块引脚
DHT dht(DHTPIN, DHTTYPE);
// RX, TX 软串口用于连接语音模块串口 
SoftwareSerial asrProSerial(4, 5); 
// Blinker设备秘钥
char auth[] = "ecfebe6af444";
// WIFI名称
char ssid[] = "TP-LINK_HA";
// WIFI密码
char pswd[] = "libaobao";

// 合宙ESP32 C3板载Led引脚
const int board_led_left = 12;
const int board_led_right = 13;

// 新建控制组件对象
BlinkerButton Button1("btn-abc");
// 前进
BlinkerButton Button_GO("btn-go");
// 后退
BlinkerButton Button_BACK("btn-back");
// 左转
BlinkerButton Button_LEFT("btn-left");
// 右转
BlinkerButton Button_RIGHT("btn-right");
// 停止
BlinkerButton Button_STOP("btn-stop");
// 左手上抬
BlinkerButton Button_LEFT_HAND_UP("btn-left-hand-up");
//左手下
BlinkerButton Button_LEFT_HAND_DOWN("btn-left-hand-down");
// 右手上抬
BlinkerButton Button_RIGHT_HAND_UP("btn-right-hand-up");
//右手下
BlinkerButton Button_RIGHT_HAND_DOWN("btn-right-hand-down");
// 抬脖子
BlinkerButton Button_NICK_UP("btn-nick-up");
// 低脖子
BlinkerButton Button_NICK_DOWN("btn-nick-down");
// 抬头
BlinkerButton Button_HEAD_UP("btn-head-up");
// 低头
BlinkerButton Button_HEAD_DOWN("btn-head-down");
// 左转头
BlinkerButton Button_HEAD_LEFT("btn-head-left");
// 右转头
BlinkerButton Button_HEAD_RIGHT("btn-head-right");
// 温度
BlinkerButton Button_TEM("btn-tem");
// 激光
BlinkerButton Button_LED("btn-led");
// 动作1
BlinkerButton Button_ACT1("btn-act1");
// 动作重置
BlinkerButton Button_RESET("btn-reset");

// 按下前进按键即会执行该函数
void button_go_callback(const String & state)
{
  if (state=="tap") {
    Button_GO.print("前进");
    Serial1.println('w');
    delay(100);
  }
  if(state=="pressup"){
    Button_GO.print("前进结束");
    Serial1.println('q');
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// 按下后退按键即会执行该函数
void button_back_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("s");
    delay(100);
    Button_BACK.print("后退");
  }
  if(state=="pressup"){
    Serial1.println("q");
    Button_BACK.print("后退结束");
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// 按下左转按键即会执行该函数
void button_left_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("a");
    Serial.println("a");
    Button_LEFT.print("左转一下");
  }
  if(state=="pressup"){
    Serial1.println("q");
    Serial.println("q");
    Button_LEFT.print("左转结束");
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// 按下右转按键即会执行该函数
void button_right_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("d");
    Serial.println("d");
    Button_RIGHT.print("右转一下");
  }
  if(state=="pressup"){
    Serial1.println("q");
    Serial.println("q");
    Button_RIGHT.print("右转结束");
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}


// 按下停止按键即会执行该函数
void button_stop_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("q");
    Serial.println("q");
    Button_STOP.print("停止");
  }
  if(state=="pressup"){
    Serial1.println("q");
    Serial.println("q");
    Button_STOP.print("停止");
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}


// 按下抬脖子执行该函数
void button_nick_up_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("k");
    Serial.println("k");
    Button_NICK_UP.print("抬脖子");
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// 按下低脖子执行该函数
void button_nick_down_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("i");
    Serial.println("i");
    Button_NICK_DOWN.print("低脖子");
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// 按下左转头执行该函数
void button_head_left_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("j");
    Serial.println("j");
    Button_HEAD_LEFT.print("左转头");
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// 按下右转头执行该函数
void button_head_right_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("l");
    Serial.println("l");
    Button_HEAD_RIGHT.print("右转头");
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// 按下右手上执行该函数
void button_right_hand_up_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("y");
    Serial.println("y");
    Button_RIGHT_HAND_UP.print("右手上");
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// 按下右手下执行该函数
void button_right_hand_down_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("h");
    Serial.println("h");
    Button_RIGHT_HAND_DOWN.print("右手下");
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// 按下左手上执行该函数
void button_left_hand_up_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("t");
    Serial.println("t");
    Button_LEFT_HAND_UP.print("左手上");
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// 按下左手下执行该函数
void button_left_hand_down_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("g");
    Serial.println("g");
    Button_LEFT_HAND_DOWN.print("左手下");
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// 按下抬头执行该函数
void button_head_up_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("r");
    Serial.println("r");
    Button_HEAD_UP.print("抬头");
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// 按下低头执行该函数
void button_head_down_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("f");
    Serial.println("f");
    Button_LEFT_HAND_DOWN.print("低头");
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// 按下动作1执行该函数
void button_act1_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("2");
    Serial.println("2");
    Button_LEFT_HAND_DOWN.print("动作1");
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// 按下重置执行该函数
void button_reset_callback(const String & state)
{
  if (state=="tap") {
    Serial1.println("3");
    Serial.println("3");
    Button_LEFT_HAND_DOWN.print("重置");
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// 按下温度执行该函数
void button_tem_callback(const String & state)
{
  if (state=="tap") {
    // 打印温度
    float h = dht.readHumidity();
    // Read temperature as Celsius (the default)
    float t = dht.readTemperature();
    String str1 = String(t, 1);
    String wendu = "温度";
    wendu.concat(str1);
    String str2 = String(h, 1);
    String shidu = "湿度";
    shidu.concat(str2);
    wendu.concat("\n");
    wendu.concat(shidu);
    Button_TEM.print(wendu);
  }
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// 按下激光执行该函数
void button_led_callback(const String & state)
{
  int currentLedLevel = digitalRead(10);
  if (state=="tap") {
    if(currentLedLevel == HIGH){
      digitalWrite(10, LOW);
      Serial.println("关闭激光");
      Button_LED.print("关闭激光");
    }
    if(currentLedLevel == LOW){
      digitalWrite(10, HIGH);
      Serial.println("开启激光");
      Button_LED.print("开启激光");
    }
  }
  
  // 板载Led交替闪亮
  setLed();
  //digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
}

// 接收到指令时 板载Led交替闪亮 方便查看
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

// 初始化板载led
void initLed(){
    pinMode(board_led_left, OUTPUT);
    pinMode(board_led_right, OUTPUT);
    digitalWrite(board_led_left, HIGH);
    digitalWrite(board_led_right, LOW);
}

void setup()
{
    Serial.begin(115200);
    // 初始化串口1 用于连接Arduino UNO 主控板
    Serial1.begin(115200, SERIAL_8N1, 0, 1);
    // 初始化软串口 用于连接语音模块接收语音识别控制信号 
    asrProSerial.begin(115200);
    // 初始化温度传感器
    dht.begin();
    // 初始化有LED的IO
    pinMode(LED_BUILTIN, OUTPUT);
    digitalWrite(LED_BUILTIN, HIGH);
   // 初始化激光引脚
    pinMode(10, OUTPUT);
    digitalWrite(10, LOW);
    // 初始化blinker
    Blinker.begin(auth, ssid, pswd);
    // 注册控制按钮组件
    // 前、后、左、右
    Button_GO.attach(button_go_callback);
    Button_BACK.attach(button_back_callback);
    Button_LEFT.attach(button_left_callback);
    Button_RIGHT.attach(button_right_callback);
    // 停止
    Button_STOP.attach(button_stop_callback);
    // 抬脖子
    Button_NICK_UP.attach(button_nick_up_callback);
    // 抬脖子
    Button_NICK_DOWN.attach(button_nick_down_callback);
    // 左转头
    Button_HEAD_LEFT.attach(button_head_left_callback);
    // 右转头
    Button_HEAD_RIGHT.attach(button_head_right_callback);
    // 抬头
    Button_HEAD_UP.attach(button_head_up_callback);
    // 低头
    Button_HEAD_DOWN.attach(button_head_down_callback);
    // 温度
    Button_TEM.attach(button_tem_callback);
    // 激光
    Button_LED.attach(button_led_callback);
    // 动作1
    Button_ACT1.attach(button_act1_callback);
    // 动作重置
    Button_RESET.attach(button_reset_callback);
    // 初始化板载led灯  12 13引脚
    initLed();
    BLINKER_DEBUG.stream(Serial);
}

void loop() {
    Blinker.run();
    // 语音识别模块是否发来了控制指令
    if(asrProSerial.available() > 0) {
     // 读取控制指令，并下发到Arduino UNO主控板
     char commend =  asrProSerial.read();
     Serial1.println(commend);
  }
}

```



### 三、舵机控制

Uno 通过 I²C 控制 PCA9685。VCC 给驱动板逻辑供电，V+ 给舵机供电。[Adafruit 接线说明](https://learn.adafruit.com/16-channel-pwm-servo-driver/hooking-it-up)

| PCA9685 引脚 | 连接位置 |
| --- | --- |
| SDA / SCL | Uno A4 / A5 |
| VCC | Uno 5V（逻辑供电） |
| V+ | 从 5 V 降压模块的正输出单独引线，电源需能提供多个舵机同时动作的电流 |
| GND | 接降压模块负输出，与 Uno 和 ESP32-C3 共地 |

网页遥控版使用 **CH0** 控制头部俯仰、**CH1** 控制左右转头、**CH2** 控制颈部、**CH5** 控制左臂、**CH7** 控制右臂。网页的 `i/k` 控制抬头/低头，`f/r` 控制伸颈/收颈。

装舵臂前先让每个舵机空载回到程序的初始位置。断电安装舵臂，再逐个小幅试动，确认装配后的机械限位。

安装 **Adafruit PWM Servo Driver Library** 及其依赖后，打开 [Uno 主控源码](firmware/WalleUno/WalleUno.ino)。该工程包含履带和舵机控制，可直接搭配上面的 ESP32-C3 网页遥控工程使用。

[旧版示例（百度网盘）](https://pan.baidu.com/s/1U4rW1MrFWgN5JhVQwd_Qtg?pwd=rghc)

#### 四、扩展模块（选配）

> 没有使用的模块请自行删除对应代码



完整版（包含所有模块）ESP32 C3代码：链接：https://pan.baidu.com/s/1AcRYgk3Fzj8J-DgBbBVwbA?pwd=453w

完整版（包含所有模块）Arduino UNO代码：链接：https://pan.baidu.com/s/1WTP7OwrzfyabWFWJCDkhqA?pwd=w5f2

使用语音控制模块前请先安装天问Block软件

天问官网 ：http://www.twen51.com/new/twen51/index.php

ASR PRO语音模块代码：https://pan.baidu.com/s/1F9mbbMGzFKIO1RYE3TRoSA?pwd=ucwb

##### 4.1 ASR PRO语音控制模块  

```c++
             
ASR PRO语音模块                          ESP32 C3

  GND     --------------------------      GND

  5V      --------------------------      5V

  PB5     --------------------------      IO06

  PB6     --------------------------      IO07


```



##### 4.2 DHT11温湿度模块 

需要安装 DHT sensor library  库

```
DHT11温湿度模块                          ESP32 C3

   +       --------------------------      3.3V

  OUT      --------------------------      IO04

  GND      --------------------------      GND

```



##### 4.3 RC522 RFID识别模块

Arduino_NFC代码：链接：https://pan.baidu.com/s/1FvI96uUmDy-ZOgpB4U8FaA?pwd=wzwa

需要安装 MFRC522 库

```
RC522 RFID模块                        Arduino UNO 开发板

  SDA     --------------------------      10

  SCA     --------------------------      13

  MOSI    --------------------------      11

  MISO    --------------------------      12
  
  GND     --------------------------      GND

  3.3V    --------------------------      3.3V


```

##### 4.4 Mini Mp3Player Mp3播放模块

需要安装 DFRobotDFPlayerMini 库

官方文档：https://wiki.dfrobot.com/DFPlayer_Mini_SKU_DFR0299

把音乐文件夹导入SD卡中

音乐链接：https://pan.baidu.com/s/15qRZ5JTXNoIE5nzJVDV0Vw?pwd=dmkf

Arduino_MP3代码：链接：https://pan.baidu.com/s/1Si77ZYmtONfURM49FJ6aQw?pwd=dpfk

![](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/4914b2a4-c0db-440c-ace7-bd53e88707b7.png)

```
                           Mini Mp3Player模块                    Arduino UNO 开发板

                                  VCC      --------------------------      5V

                                  RX       --------------------------      2

                                  TX       --------------------------      3

                                  DAC_R    --------------------------    不接线

                                  DAC_1    --------------------------    不接线  
                                  
        喇叭1  ----------------   SPK_1    

                                  GND      --------------------------      GND

        喇叭2  ----------------   SPK_2   


```



##### 4.5 红色激光 

```
 红色激光头                               ESP32 C3

   +       --------------------------      IO10

  GND      --------------------------      GND

```



#### 问题Q&A

为了更快的排查问题，解决问题，按一下图中的定义来约定一二三段通信。

首先看控制链路的原理图：

![](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/81ce8665-134e-4528-b9ca-a2116960c94c.png)



整体连接图：

![](https://ipai-saas.obs.cn-east-3.myhuaweicloud.com:443/84074bb4-8cf3-4a6d-a3c8-c5e5ad229085.png)



##### 控制不了？没反应？

（1）首先确保H5控制端和ESP32都连接上了mqtt服务器。

（2）一段通信：H5控制端连接mqtt服务器后，点击发送指令，如果页面自己能收到指令并打印日志，则证明一段通信没问题。

（3）二段通信：H5发送指令后，ESP32串口有相应日志输出，并且板载Led交替闪烁。

（4）三段通信：H5发送指令后，UNO串口有相应日志输出。

##### ESP32连接不上MQTT服务器？

1.mqtt的topic是否已替换

2.WIFI和密码是否已替换

#### 如何提问？

先确保以上链路的通信没问题之后，在检查模块接线。

1.开发板代码版本、问题描述

2.ESP32串口日志截图

3.UNO串口日志截图



第一次写教程录视频，难免有些卡壳和不足，如有错误之处还请指正，请见谅。

如果感觉对你有帮助的话，请帮忙点个一键三连，谢谢。

#### 未完待续。视频教程还在陆续制作中，文档会同步更新，敬请期待！

