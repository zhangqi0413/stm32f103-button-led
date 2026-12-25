# stm32f103-button-led

基于 STM32F103C8T6（Blue Pill）的裸机按键 / LED / USART 实验，使用寄存器级 C 代码，不依赖 HAL 或标准外设库。

## 功能

- 板载 LED（PC13，低电平点亮）三种模式：慢闪 500 ms、快闪 100 ms、常亮
- 用户按键 PA0：EXTI0 下降沿中断，软件消抖 30 ms，切换 LED 模式
- SysTick 1 ms 时基
- USART1 115200 8N1：上电打印启动信息，按键切换时打印模式，每秒打印心跳
- 完全裸机：自己写启动文件、向量表、链接脚本

## 硬件 / Wokwi 接线

| 连接 | Wokwi 引脚 |
|---|---|
| LED 正极 → PC13，负极 → GND | `led1:A` → `bluepill:C13`，`led1:C` → `bluepill:GND.2` |
| 按键一端 → PA0，另一端 → GND（内部上拉） | `btn:L` → `bluepill:A0`，`btn:R` → `bluepill:GND.2` |
| USB-UART 的 TX → PA10（USART1_RX） | `uart_bridge:TX` → `bluepill:A10` |
| USB-UART 的 RX → PA9（USART1_TX） | `uart_bridge:RX` → `bluepill:A9` |
| USB-UART GND → GND | `uart_bridge:GND` → `bluepill:GND.2` |

板载 LED 在 PC13 上（低电平点亮）。接线定义见 `diagram.json`。

## 目录结构

```
stm32f103-button-led/
├─ src/
│  ├─ stm32f103.h     # RCC / GPIO / USART / EXTI / SysTick 寄存器定义
│  ├─ startup.c       # 向量表、Reset_Handler（.data/.bss 初始化）
│  └─ main.c          # 初始化、中断处理、LED 状态机、串口输出
├─ linker/
│  └─ stm32f103c8.ld  # FLASH 64K / RAM 20K
├─ diagram.json       # Wokwi 电路
├─ wokwi.toml         # Wokwi 配置（firmware = build/firmware.elf）
├─ build.ps1          # Windows 构建脚本
├─ Makefile
└─ README.md
```

## 构建（需要 arm-none-eabi-gcc）

PowerShell：

```powershell
.\build.ps1
```

如果系统提示“禁止运行脚本”，用：

```powershell
powershell -ExecutionPolicy Bypass -File .\build.ps1
```

或使用 `make`（需将工具链加入 PATH）：

```bash
make
```

构建产物：`build/firmware.elf`、`build/firmware.bin`、`build/firmware.map`。

本地构建结果（GNU Arm Embedded Toolchain 16.2.Rel1）：

```
   text    data     bss     dec     hex filename
    840       0      16     856     358 build/firmware.elf
```

## 在 Wokwi 中运行

1. 在 VS Code 安装 **Wokwi for VS Code** 扩展并激活（免费 license，需要 Wokwi 账号）。
2. 先执行 `.\build.ps1` 生成 `build/firmware.elf`。
3. 在仓库根目录按 `F1` → `Wokwi: Start Simulator`。
4. 按图中的 `btn` 按钮切换 LED 模式，串口监视器（USART1，115200）查看输出。

预期串口输出：

```
BOOT stm32f103-button-led
t=1000 ms, mode=0
button: mode=1 (fast blink (100 ms))
t=2000 ms, mode=1
...
```

## 状态与局限

- 背景：作者在校期间用实物开发板完成过 STM32 课程实验（LED、按键、定时器、蜂鸣器），已在开发板上验证通过。本仓库是在此基础上用寄存器级裸机方式重写的扩展版（加入 EXTI0 中断、SysTick 1ms 时基、USART1 日志）。
- **本地 `arm-none-eabi-gcc` 编译通过**（text 840 字节，无警告），并检查了向量表地址（Reset_Handler / SysTick_Handler / EXTI0_IRQHandler 均指向正确位置）。
- **本仓库这版代码尚未在实板或 Wokwi 仿真中运行验证**（只完成了编译与静态检查）。如果你在 Wokwi 里跑通，欢迎提 issue/PR。
- 时钟使用复位默认的 HSI 8 MHz，未配置 PLL；`USART1->BRR = 0x45` 对应约 115200 波特率。
- 按键消抖比较粗略（30 ms 时间窗），只适用于实验；不是生产级实现。
- 未使用 TIM2/TIM3 等通用定时器，时基来自 Cortex-M3 内核的 SysTick。
- `docs/` 里没有接线照片（这是仿真项目，没有实物）。

## 参考

- STM32F103x8/xB Datasheet, RM0008 Reference manual
- Wokwi STM32 Blue Pill 文档：https://docs.wokwi.com/parts/board-stm32-bluepill
- Wokwi 项目配置：https://docs.wokwi.com/vscode/project-config
