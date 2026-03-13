# AUTOSAR Classic LED Button Demo 用户指南

## 目的
本指南旨在帮助用户理解AUTOSAR Classic LED Button Demo项目的结构、功能和使用方法。该项目是一个基于C++17的AUTOSAR Classic风格的PC模拟，展示了如何在分层架构下实现基本的按钮-LED控制功能。

## AUTOSAR风格解释
AUTOSAR（Automotive Open System Architecture）是汽车电子领域的开放式系统架构标准，旨在提高软件的可移植性、可扩展性和可靠性。AUTOSAR Classic是针对传统汽车电子控制单元（ECU）的架构，采用分层设计，将软件分为应用层、运行时环境（RTE）和基础软件（BSW）。

## 层次解释
### 1. Application Layer（应用层）
- 包含ButtonLedController SWC（软件组件）
- 负责实现应用逻辑，如读取按钮状态并控制LED
- 通过RTE与基础软件交互

### 2. RTE (Run-Time Environment)（运行时环境）
- 提供应用层与基础软件之间的标准化接口
- 实现Rte_Read_ButtonState(bool&)和Rte_Write_LedCommand(bool)函数
- 隐藏底层硬件细节，使应用层代码与硬件无关

### 3. IoHwAb (IO Hardware Abstraction)（IO硬件抽象层）
- 封装硬件操作，提供更高级别的接口
- 实现ReadButton()和WriteLed(bool)函数
- 连接RTE和Drivers层

### 4. Drivers（驱动层）
- 模拟MCAL（微控制器抽象层）功能
- 包含Port Driver和Dio Driver
- 直接操作硬件（在本项目中是模拟的）

### 5. Services（服务层）
- 提供调度器等系统服务
- 实现100ms周期性任务的调度

### 6. Common（公共层）
- 提供日志等通用功能
- 被其他所有层使用

## 模块解释
### Port Driver
- **功能**：配置引脚方向，存储模式，记录初始化过程
- **接口**：init(), setDirection(), setMode(), getDirection(), getMode()

### Dio Driver
- **功能**：读写引脚状态，切换引脚状态，存储状态，记录操作
- **接口**：init(), write(), read(), toggle(), getState()

### IoHwAb
- **功能**：提供按钮读取和LED控制的高级接口
- **接口**：init(), ReadButton(), WriteLed(bool)

### Scheduler/Timer Service
- **功能**：100ms周期性任务，启动/停止/ tick，记录执行过程
- **接口**：init(), start(), stop(), tick(), registerPeriodicTask()

### RTE
- **功能**：提供应用层与基础软件之间的接口
- **接口**：init(), Rte_Read_ButtonState(bool&), Rte_Write_LedCommand(bool)

### Application SWC (ButtonLedController)
- **功能**：实现按钮状态读取和LED控制逻辑
- **接口**：init(), run()

## 运行时流程
1. **初始化阶段**：
   - 初始化Common模块（Logger）
   - 初始化Drivers模块（Port, Dio）
   - 初始化IoHwAb模块
   - 初始化RTE模块
   - 初始化Application模块（ButtonLedController）
   - 初始化Services模块（Scheduler）
   - 注册周期性任务

2. **运行阶段**：
   - 启动Scheduler
   - 每100ms，Scheduler触发周期性任务
   - ButtonLedController::run()被调用：
     - 模拟按钮按下（根据预定义的序列）
     - 通过RTE读取按钮状态
     - 处理按钮状态并决定LED状态
     - 通过RTE写入LED命令
     - 更新序列索引和周期计数

3. **结束阶段**：
   - 运行10个完整周期后，停止Scheduler
   - 程序退出

## 示例输出解释
示例输出（demo_output/sample_output.txt）展示了项目运行时的日志信息，包括：
- 模块初始化过程
- 周期性任务执行
- 按钮状态读取
- LED控制命令
- 周期完成情况

每个日志条目包含时间戳、日志级别、模块名称和消息内容，清晰地展示了整个流程。

## 扩展
### 增加更多传感器和执行器
- 可以在IoHwAb层添加更多函数，如ReadTemperature(), WriteMotorSpeed()等
- 在Drivers层添加相应的驱动支持
- 在Application层实现更复杂的控制逻辑

### 添加更多AUTOSAR模块
- 可以添加CAN通信模块，实现与其他ECU的通信
- 添加诊断模块，实现故障检测和报告
- 添加内存管理模块，实现数据存储和管理

## 迁移到实际MCU
### 步骤
1. **硬件适配**：
   - 替换Drivers层的模拟实现，使用实际MCU的寄存器操作
   - 配置实际的引脚映射

2. **系统适配**：
   - 替换Scheduler的实现，使用MCU的定时器中断
   - 调整内存分配和资源管理

3. **编译适配**：
   - 使用针对目标MCU的交叉编译器
   - 调整CMake配置以支持目标平台

4. **测试验证**：
   - 在实际硬件上测试功能
   - 验证性能和可靠性

### 注意事项
- 实际MCU的资源有限，可能需要优化代码大小和内存使用
- 实际硬件的实时性要求可能更高，需要调整调度策略
- 可能需要添加硬件故障检测和容错机制
