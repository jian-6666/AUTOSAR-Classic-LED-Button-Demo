# AUTOSAR Classic LED Button Demo 需求文档

## 背景
随着汽车电子系统的复杂性不断增加，AUTOSAR（Automotive Open System Architecture）作为一种标准化的软件架构，已经成为汽车电子领域的重要标准。AUTOSAR Classic架构适用于传统的汽车电子控制单元（ECU），采用分层设计，提高了软件的可移植性、可扩展性和可靠性。

本项目旨在创建一个基于C++17的AUTOSAR Classic风格的LED按钮演示，运行在PC上的模拟环境中，而非实际硬件。该项目将展示AUTOSAR Classic的分层架构和基本功能，同时保持代码的可移植性，以便将来可以迁移到实际的MCU上。

## 目标
1. 实现一个符合AUTOSAR Classic风格的分层架构
2. 实现基本的按钮-LED控制功能
3. 提供清晰的日志记录，展示整个系统的运行流程
4. 确保代码的可移植性，以便将来可以迁移到实际的MCU上
5. 提供完整的项目文档，包括设计文档、用户指南等

## 功能需求
1. **Port Driver**：
   - 配置引脚方向（输入/输出）
   - 存储引脚模式（GPIO/ALTERNATE/ANALOG）
   - 记录初始化过程

2. **Dio Driver**：
   - 读取引脚状态
   - 写入引脚状态
   - 切换引脚状态
   - 存储引脚状态
   - 记录操作过程

3. **IoHwAb**：
   - 提供ReadButton()函数，读取按钮状态
   - 提供WriteLed(bool)函数，控制LED状态

4. **Scheduler/Timer Service**：
   - 实现100ms周期性任务
   - 提供启动/停止/ tick功能
   - 记录执行过程

5. **RTE**：
   - 提供Rte_Read_ButtonState(bool&)函数，读取按钮状态
   - 提供Rte_Write_LedCommand(bool)函数，控制LED状态

6. **Application SWC**：
   - 实现ButtonLedController软件组件
   - 读取按钮状态
   - 控制LED状态
   - 模拟按钮按下序列：false,false,true,true,true,false,false,true,false,false
   - 自动运行至少10个完整周期

7. **Common**：
   - 提供日志功能，支持不同级别的日志输出
   - 提供时间戳功能

## 非功能需求
1. **可移植性**：
   - 代码应具有良好的可移植性，以便将来可以迁移到实际的MCU上
   - 避免使用平台特定的功能

2. **可读性**：
   - 代码应清晰、可读、专业
   - 遵循C++17标准
   - 采用头文件/源文件分离的结构

3. **性能**：
   - 模拟运行应高效执行
   - 日志记录不应显著影响性能

4. **可维护性**：
   - 代码应模块化，便于维护和扩展
   - 提供完整的文档

## 流程
1. **初始化流程**：
   - 初始化Common模块（Logger）
   - 初始化Drivers模块（Port, Dio）
   - 初始化IoHwAb模块
   - 初始化RTE模块
   - 初始化Application模块（ButtonLedController）
   - 初始化Services模块（Scheduler）
   - 注册周期性任务

2. **运行流程**：
   - 启动Scheduler
   - 每100ms，Scheduler触发周期性任务
   - ButtonLedController::run()被调用：
     - 模拟按钮按下（根据预定义的序列）
     - 通过RTE读取按钮状态
     - 处理按钮状态并决定LED状态
     - 通过RTE写入LED命令
     - 更新序列索引和周期计数

3. **结束流程**：
   - 运行10个完整周期后，停止Scheduler
   - 程序退出

## 约束
1. **技术约束**：
   - 使用C++17标准
   - 使用CMake构建系统
   - 支持Windows/Linux平台
   - 不使用第三方库
   - 不使用GUI
   - 不使用多线程

2. **设计约束**：
   - 遵循AUTOSAR Classic的分层架构
   - 代码应简洁，避免过度工程化
   - 所有代码应分为头文件和源文件
   - 不应将所有代码放在main.cpp中

3. **交付约束**：
   - 提供完整的项目文件，包括源代码、构建文件和文档
   - 代码必须能够编译和运行
   - 提供示例输出

## 交付物
1. **源代码**：
   - 分层架构的C++17代码
   - 包含所有必要的模块和功能

2. **构建文件**：
   - CMakeLists.txt文件

3. **文档**：
   - README.md：项目概述、架构、模块描述、项目结构、构建/运行说明、演示行为、未来计划
   - UserGuide.md：目的、AUTOSAR风格解释、层次解释、模块解释、运行时流程、示例输出解释、扩展、迁移到实际MCU
   - Requirements_CN.md：背景、目标、功能需求、非功能需求、流程、约束、交付物
   - Design.md：架构、层次职责、类/模块设计、接口、运行时序列、迁移注意事项
   - TaskList.md：按模块划分的任务、优先级、状态占位符、实现顺序

4. **示例输出**：
   - demo_output/sample_output.txt：模拟运行的示例输出
