# AUTOSAR Classic LED Button Demo

## 项目概述
这是一个基于C++17的AUTOSAR Classic风格的LED按钮演示项目，运行在PC上的模拟环境中，而非实际硬件。该项目旨在展示AUTOSAR Classic的分层架构和基本功能，同时保持代码的可移植性，以便将来可以迁移到实际的MCU上。

## 架构
项目采用AUTOSAR Classic的分层架构，包括以下层次：
- **Application Layer**：应用层，包含ButtonLedController SWC
- **RTE (Run-Time Environment)**：运行时环境，提供应用层与基础软件之间的接口
- **IoHwAb (IO Hardware Abstraction)**：IO硬件抽象层，封装硬件操作
- **Drivers**：驱动层，模拟MCAL（微控制器抽象层）功能
- **Services**：服务层，提供调度器等服务
- **Common**：公共层，提供日志等通用功能

## 模块描述
- **Port Driver**：配置引脚方向，存储模式，记录初始化过程
- **Dio Driver**：读写引脚状态，切换引脚状态，存储状态，记录操作
- **IoHwAb**：提供ReadButton()和WriteLed(bool)函数
- **Scheduler/Timer Service**：100ms周期性任务，启动/停止/ tick，记录执行过程
- **RTE**：提供Rte_Read_ButtonState(bool&)和Rte_Write_LedCommand(bool)函数
- **Application SWC**：ButtonLedController，实现按钮状态读取和LED控制逻辑

## 项目结构
```
CMakeLists.txt
README.md
docs/
  UserGuide.md
  Requirements_CN.md
  Design.md
  TaskList.md
include/
  common/
  drivers/
  iohwab/
  rte/
  services/
  app/
src/
  common/
  drivers/
  iohwab/
  rte/
  services/
  app/
  main.cpp
demo_output/
  sample_output.txt
```

## 构建和运行说明
### 构建
1. 确保安装了CMake 3.14或更高版本
2. 在项目根目录创建build目录：`mkdir build`
3. 进入build目录：`cd build`
4. 运行CMake：`cmake ..`
5. 构建项目：`cmake --build .`

### 运行
- 在build目录中运行生成的可执行文件：`./Autosar_Classic_LED_Button_Demo`

## 演示行为
- 使用按钮序列：false,false,true,true,true,false,false,true,false,false
- 自动运行至少10个完整周期
- 每100ms：
  - 调度器触发应用
  - 应用通过RTE读取按钮状态
  - 应用决定LED的开/关状态
  - 应用通过RTE写入LED命令
  - 日志清晰显示完整流程

## 未来计划
- 迁移到实际MCU硬件
- 增加更多传感器和执行器
- 实现更复杂的应用逻辑
- 添加更多AUTOSAR模块，如CAN通信、诊断等
- 优化代码以满足实际嵌入式系统的资源约束

## GitHub相关
### 克隆项目
```bash
git clone <repository_url>
cd Autosar_Classic_LED_Button_Demo
```

### 贡献代码
1. Fork项目
2. 创建特性分支
3. 提交更改
4. 推送到分支
5. 创建Pull Request
