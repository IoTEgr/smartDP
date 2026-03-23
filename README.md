# smartDP - 智能数字植物监控系统

基于 Qt 和 MQTT 协议开发的智能农业/植物环境监控上位机程序，可实时接收传感器数据并远程控制执行器设备。

## 界面截图

![主界面](screenshots/主界面.png)

## 功能介绍

### 环境数据实时监测
| 传感器 | 显示单位 | MQTT 消息前缀 |
|--------|----------|--------------|
| 温度   | °C       | `t`          |
| 湿度   | %        | `h`          |
| 光照强度 | lux    | `l`          |
| VOCs 浓度 | ppm   | `v`          |

### 设备远程控制
| 设备     | 打开指令 | 关闭指令 |
|----------|----------|----------|
| 风扇     | `pon`    | `poff`   |
| 加热器   | `ron`    | `roff`   |
| 补光灯   | `lon`    | `loff`   |
| 抽水泵   | `con`    | `coff`   |

## 技术栈

- **开发框架**：Qt 6（Widgets + MQTT 模块）
- **通信协议**：MQTT（端口 1883）
- **云平台**：华为云 IoTDA（华东三区）
- **编译标准**：C++17

## 项目结构

```
smartDP/
├── main.cpp            # 程序入口
├── mainwindow.cpp      # 主窗口逻辑（MQTT 连接与消息处理）
├── mainwindow.h        # 主窗口头文件
├── mainwindow.ui       # Qt Designer UI 文件
├── smartDP.pro         # Qt 工程文件
├── pic.qrc             # 资源文件
├── images/             # 设备状态图标资源
│   ├── fanopen.png
│   ├── fanclose.png
│   ├── waterheater.png
│   ├── waterheateropen.png
│   ├── ledsopen.png
│   ├── ledsclose.png
│   ├── waterpump.png
│   ├── waterpumpopen.png
│   ├── temperature.png
│   ├── humidity.png
│   ├── lightintensity.png
│   └── VOCs.png
└── screenshots/        # 界面截图
    └── 主界面.png
```

## 环境依赖

- Qt 6.x（需包含 `QtMqtt` 模块）
- C++17 兼容编译器（MSVC / MinGW / GCC）

> ⚠️ `QtMqtt` 模块在部分 Qt 发行版中需单独安装，请确认已启用该模块。

## 编译与运行

1. 使用 **Qt Creator** 打开 `smartDP.pro`
2. 选择合适的 Kit（需包含 QtMqtt 支持）
3. 点击 **构建** 并运行

## MQTT 连接配置

连接参数在 `mainwindow.h` 中定义：

```cpp
QString mqtturl   = "fc391b9718.st1.iotda-device.cn-east-3.myhuaweicloud.com";
quint16 mqttport  = 1883;
QString subtopic  = "data";          // 订阅传感器数据
QString pubtopic  = "$oc/devices/.../sys/messages/up"; // 发布控制指令
```

如需更换设备，修改 `clientid`、`username`、`password` 等字段即可。
