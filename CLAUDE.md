# CLAUDE.md — STM32F103C8T6 USART串口收发

## 技术栈

- **MCU**: STM32F103C8T6（Cortex-M3, 64KB Flash, 20KB SRAM, 72MHz）
- **库**: ST 标准外设库 v3.5.0
- **构建工具**: Keil MDK uVision5 + EIDE (VSCode 插件 `cl.eide`)
- **调试器**: ST-Link (SWD)

## 目录结构

```
├── Start/           CMSIS 启动 + system_stm32f10x
├── Library/         ST 标准外设库 v3.5.0
├── System/          Delay.c/h — SysTick 延时
├── Hardwera/        Serial.c/h — USART1 收发驱动
│                    OLED.c/h — OLED 显示
├── User/            main.c, stm32f10x_conf.h, stm32f10x_it.c/h
└── build/Objects/Listings/
```

## 硬件引脚映射

| 引脚 | 功能 | 连接目标 |
|------|------|----------|
| PA9 | USART1_TX AF PP | 串口 TX → PC/CH340 |
| PA10 | USART1_RX Floating Input | 串口 RX ← PC/CH340 |
| PB5 | GPIO Out OD | OLED SCL |
| PB6 | GPIO Out OD | OLED SDA |

## Serial 驱动 (Hardwera/Serial.c/h)

### 配置
- USART1, TX+RX, 9600 baud, 8N1
- 接收: 中断方式 (USART_IT_RXNE), 存入 RXData
- 发送: 阻塞查询 TXE

### API
- `Serial_Init()` — 初始化 USART1 TX/RX + 中断
- `Serial_SendByte/SendArray/SendString/SendNumber/Printf()` — 发送
- `Serial_GetRxFlag()` — 检查接收标志
- `Serial_GetRxData()` — 读取接收到的字节
- ISR: `USART1_IRQHandler` — RXNE 中断置标志+存数据

## 功能说明

USART1 中断接收单字节，主循环轮询标志位。收到数据后回传并显示在 OLED 上。实现双向通信：PC→STM32 (RX 中断) + STM32→PC (TX 阻塞)。

## 编码规范
- 编码: UTF-8，注释用中文

## Git 规范
```
main              ← 稳定分支
提交: feat:/fix:/docs: 格式
```

## 构建命令
```
Keil:  打开 Project.uvprojx → F7 编译 → F8 烧录
EIDE:  Ctrl+Shift+P → "EIDE: Build"
```

## 注意事项
- `USE_STDPERIPH_DRIVER` + `STM32F10X_MD` 必须定义
- 启动文件 `startup_stm32f10x_md.s`
- RX 使用中断, TX 使用阻塞查询
