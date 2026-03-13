# AUTOSAR Classic LED Button Demo 验收测试指南

## 项目验收目的
本指南旨在帮助初学者验证AUTOSAR Classic LED Button Demo项目的功能是否正确实现，确保项目符合需求文档中的要求。

## 环境准备
- 安装C++17兼容的编译器（如g++ 8.1.0或更高版本）
- 确保命令行环境可以执行编译和运行命令
- 下载完整的项目代码

## Windows构建步骤
1. 打开PowerShell终端
2. 进入项目根目录
3. 执行以下命令：
   ```powershell
   g++ -std=c++17 -Iinclude src/common/Logger.cpp src/drivers/Port.cpp src/drivers/Dio.cpp src/iohwab/IoHwAb.cpp src/rte/Rte.cpp src/services/Scheduler.cpp src/app/ButtonLedController.cpp src/main.cpp -o Autosar_Classic_LED_Button_Demo.exe
   ```

## Linux构建步骤
1. 打开终端
2. 进入项目根目录
3. 执行以下命令：
   ```bash
   g++ -std=c++17 -Iinclude src/common/Logger.cpp src/drivers/Port.cpp src/drivers/Dio.cpp src/iohwab/IoHwAb.cpp src/rte/Rte.cpp src/services/Scheduler.cpp src/app/ButtonLedController.cpp src/main.cpp -o Autosar_Classic_LED_Button_Demo
   ```

## 运行步骤
1. 在项目根目录执行：
   - Windows: `./Autosar_Classic_LED_Button_Demo.exe`
   - Linux: `./Autosar_Classic_LED_Button_Demo`

## 我应该看到什么输出
- 初始化各个模块的日志信息
- 每100ms执行一次的周期性任务日志
- 按钮状态读取和LED控制的详细日志
- 完成10个周期的提示信息
- 程序结束的提示信息

## 如何判断功能正确
1. **构建成功**：编译过程没有错误，生成了可执行文件
2. **运行成功**：程序能够正常运行并结束
3. **日志完整**：日志中包含了所有必要的操作信息
4. **逻辑正确**：
   - 按钮状态为true时，LED状态也为true
   - 按钮状态为false时，LED状态也为false
   - 程序运行了至少10个完整周期
   - 预定义的按钮序列被正确使用

## 常见错误及处理办法
1. **编译错误**：
   - 错误：`g++: command not found`
   - 处理：安装g++编译器或使用其他C++17兼容的编译器

2. **运行错误**：
   - 错误：`找不到可执行文件`
   - 处理：确保编译成功并生成了可执行文件

3. **功能错误**：
   - 错误：LED状态与按钮状态不一致
   - 处理：检查ButtonLedController中的逻辑实现

## 如何快速向面试官演示这个项目
1. **准备**：确保项目已经编译成功
2. **演示步骤**：
   - 展示项目结构，说明分层架构
   - 运行程序，展示完整的运行流程
   - 解释关键代码部分，如ButtonLedController的逻辑
   - 展示日志输出，说明各个层次的操作
   - 强调项目的可移植性和可扩展性

## 一句话解释每一层的作用
- **Application**：实现业务逻辑，控制按钮和LED
- **RTE**：提供标准化接口，隐藏底层细节
- **IoHwAb**：封装硬件操作，提供高级接口
- **Drivers**：直接操作硬件，模拟MCAL功能
- **Services**：提供系统服务，如调度器
- **Common**：提供通用功能，如日志
