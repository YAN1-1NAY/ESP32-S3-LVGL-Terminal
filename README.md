# ESP32-S3 触摸终端

ESP32-S3 + LVGL 的触摸屏练习项目。目前仓库是放件、取件和 Wi-Fi 设置界面这一版。

## 当前版本

- 开机显示图片和 GIF，点击屏幕进入主界面。
- 放件、取件两页分别维护数字键盘和输入框；设置页用于配置 Wi-Fi。
- 显示使用 TFT_eSPI，触摸使用 GT911，界面使用 LVGL 8.4。

源码中还有 MQTT、HTTP 和网络对时模块。当前 main 分支的网络初始化、MQTT 循环等入口未启用，暂不作为完整联网终端演示。

## 工程入口

| 文件 | 内容 |
| --- | --- |
| [platformio.ini](platformio.ini) | ESP32-S3 开发板配置和依赖 |
| [src/main.cpp](src/main.cpp) | 启动界面、初始化和主循环 |
| [src/ui/mainPage.cpp](src/ui/mainPage.cpp) | 主界面和分页 |
| [src/wifiUtil.cpp](src/wifiUtil.cpp) | Wi-Fi 模块 |
| [src/mqttService.cpp](src/mqttService.cpp) | MQTT 模块 |
| [src/HttpUtils.cpp](src/HttpUtils.cpp) | HTTP 请求 |

## 编译

使用 VS Code + PlatformIO 打开仓库，环境为 `esp32-s3-devkitc-1`（Arduino）。

```sh
pio run
```

烧录前按手上的屏幕、触摸模块和开发板核对引脚及屏幕驱动配置。串口波特率为 115200。联网服务的地址和账号需要按自己的环境设置，不要提交真实密钥。
