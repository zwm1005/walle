# DIY WALL-E Robot

[简体中文](README.md) | English

Build a 3D-printed WALL-E you can drive from your phone. Its two tracks let it turn in place, and small servos let it turn its head, tilt its neck, and move each arm independently.

![Finished 3D-printed WALL-E robot](images/walle/product-overview-studio-20261026.png)

## How it works

An ESP32-C3 receives commands over Wi-Fi and passes them to an Arduino Uno R3. The Uno drives the two track motors through an L298N motor driver and positions the joints through a PCA9685 servo controller. You can use the Blinker app as a remote or host the browser-based controller and send commands over MQTT.

The tracks and joints make a good first build. Once they work, you can add voice commands with an ASR PRO module, play sound clips with a Mini MP3 Player, or have WALL-E recognize RFID tags with an RC522 reader.

## Build guide

The illustrated tutorial by **李不胖谁胖** is in Chinese. These links jump to the parts list, wiring diagrams, and Arduino sketches.

- [Parts and materials](README.md#物料清单bom)
- [Remote control setup](README.md#一web控制端)
- [Track motors and wiring](README.md#二履带电机控制)
- [Servo wiring and code](README.md#三舵机控制)
- [Optional modules](README.md#四扩展模块选配)

The author also hosts the tutorial and an AI build assistant on the [project website](https://werfamily.fun/posts/walle-diy/).
