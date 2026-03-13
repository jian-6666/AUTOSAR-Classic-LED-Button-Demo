# AUTOSAR Classic LED Button Demo 设计文档

## 架构
本项目采用AUTOSAR Classic的分层架构，从上到下依次为：

1. **Application Layer**（应用层）
2. **RTE (Run-Time Environment)**（运行时环境）
3. **IoHwAb (IO Hardware Abstraction)**（IO硬件抽象层）
4. **Drivers**（驱动层）
5. **Services**（服务层）
6. **Common**（公共层）

这种分层架构的优点是：
- 每一层都有明确的职责
- 层与层之间通过标准化的接口通信
- 提高了代码的可移植性和可维护性
- 便于未来的扩展和迁移

## 层次职责
### 1. Application Layer（应用层）
- **职责**：实现应用逻辑，如读取按钮状态并控制LED
- **组件**：ButtonLedController SWC
- **接口**：通过RTE与其他层交互

### 2. RTE (Run-Time Environment)（运行时环境）
- **职责**：提供应用层与基础软件之间的标准化接口
- **接口**：Rte_Read_ButtonState(bool&), Rte_Write_LedCommand(bool)
- **作用**：隐藏底层硬件细节，使应用层代码与硬件无关

### 3. IoHwAb (IO Hardware Abstraction)（IO硬件抽象层）
- **职责**：封装硬件操作，提供更高级别的接口
- **接口**：ReadButton(), WriteLed(bool)
- **作用**：连接RTE和Drivers层，提供更抽象的硬件操作接口

### 4. Drivers（驱动层）
- **职责**：模拟MCAL（微控制器抽象层）功能，直接操作硬件
- **组件**：Port Driver, Dio Driver
- **接口**：
  - Port: init(), setDirection(), setMode(), getDirection(), getMode()
  - Dio: init(), write(), read(), toggle(), getState()

### 5. Services（服务层）
- **职责**：提供系统服务，如调度器
- **组件**：Scheduler
- **接口**：init(), start(), stop(), tick(), registerPeriodicTask()

### 6. Common（公共层）
- **职责**：提供通用功能，如日志
- **组件**：Logger
- **接口**：log(), debug(), info(), warning(), error()

## 类/模块设计
### 1. Logger（Common层）
- **设计**：单例模式
- **职责**：提供日志功能，支持不同级别的日志输出
- **成员变量**：无
- **成员函数**：
  - getInstance()：获取单例实例
  - log(Level, string, string)：记录日志
  - debug(string, string)：记录调试级别日志
  - info(string, string)：记录信息级别日志
  - warning(string, string)：记录警告级别日志
  - error(string, string)：记录错误级别日志
  - getTimestamp()：获取时间戳
  - levelToString(Level)：将日志级别转换为字符串

### 2. Port（Drivers层）
- **设计**：单例模式
- **职责**：配置引脚方向，存储模式
- **成员变量**：
  - directions[MAX_PINS]：存储每个引脚的方向
  - modes[MAX_PINS]：存储每个引脚的模式
  - logger：日志实例
- **成员函数**：
  - getInstance()：获取单例实例
  - init()：初始化Port驱动
  - setDirection(uint8_t, Direction)：设置引脚方向
  - setMode(uint8_t, Mode)：设置引脚模式
  - getDirection(uint8_t)：获取引脚方向
  - getMode(uint8_t)：获取引脚模式

### 3. Dio（Drivers层）
- **设计**：单例模式
- **职责**：读写引脚状态，切换引脚状态，存储状态
- **成员变量**：
  - states[MAX_PINS]：存储每个引脚的状态
  - logger：日志实例
- **成员函数**：
  - getInstance()：获取单例实例
  - init()：初始化Dio驱动
  - write(uint8_t, bool)：写入引脚状态
  - read(uint8_t)：读取引脚状态
  - toggle(uint8_t)：切换引脚状态
  - getState(uint8_t)：获取引脚状态

### 4. IoHwAb（IoHwAb层）
- **设计**：单例模式
- **职责**：提供按钮读取和LED控制的高级接口
- **成员变量**：
  - logger：日志实例
  - port：Port驱动实例
  - dio：Dio驱动实例
- **成员函数**：
  - getInstance()：获取单例实例
  - init()：初始化IoHwAb
  - ReadButton()：读取按钮状态
  - WriteLed(bool)：控制LED状态

### 5. Scheduler（Services层）
- **设计**：单例模式
- **职责**：实现100ms周期性任务的调度
- **成员变量**：
  - logger：日志实例
  - periodicTask：周期性任务函数
  - running：运行状态
  - tickCount：tick计数器
- **成员函数**：
  - getInstance()：获取单例实例
  - init()：初始化Scheduler
  - start()：启动Scheduler
  - stop()：停止Scheduler
  - tick()：处理tick事件
  - registerPeriodicTask(TaskFunction)：注册周期性任务

### 6. Rte（RTE层）
- **设计**：单例模式
- **职责**：提供应用层与基础软件之间的接口
- **成员变量**：
  - logger：日志实例
  - ioHwAb：IoHwAb实例
- **成员函数**：
  - getInstance()：获取单例实例
  - init()：初始化RTE
  - Rte_Read_ButtonState(bool&)：读取按钮状态
  - Rte_Write_LedCommand(bool)：控制LED状态

### 7. ButtonLedController（Application层）
- **设计**：单例模式
- **职责**：实现按钮状态读取和LED控制逻辑
- **成员变量**：
  - logger：日志实例
  - rte：RTE实例
  - sequenceIndex：序列索引
  - cycleCount：周期计数
- **成员函数**：
  - getInstance()：获取单例实例
  - init()：初始化ButtonLedController
  - run()：运行按钮-LED控制逻辑
  - simulateButtonPress()：模拟按钮按下
  - processButtonState(bool)：处理按钮状态

## 接口
### 1. 层间接口
- **Application → RTE**：
  - Rte_Read_ButtonState(bool&)：读取按钮状态
  - Rte_Write_LedCommand(bool)：控制LED状态

- **RTE → IoHwAb**：
  - ReadButton()：读取按钮状态
  - WriteLed(bool)：控制LED状态

- **IoHwAb → Drivers**：
  - Port::setDirection(uint8_t, Direction)：设置引脚方向
  - Port::setMode(uint8_t, Mode)：设置引脚模式
  - Dio::read(uint8_t)：读取引脚状态
  - Dio::write(uint8_t, bool)：写入引脚状态

- **Application → Services**：
  - Scheduler::registerPeriodicTask(TaskFunction)：注册周期性任务

- **Main → All**：
  - 初始化所有模块
  - 启动/停止Scheduler

### 2. 模块内部接口
每个模块内部的接口已经在类/模块设计部分详细描述。

## 运行时序列
### 初始化序列
1. **Main**：创建Logger实例
2. **Main**：调用Port::init()
3. **Main**：调用Dio::init()
4. **Main**：调用IoHwAb::init()
5. **Main**：调用Rte::init()
6. **Main**：调用ButtonLedController::init()
7. **Main**：调用Scheduler::init()
8. **Main**：调用Scheduler::registerPeriodicTask()，注册ButtonLedController::run()
9. **Main**：调用Scheduler::start()

### 运行时序列（每100ms）
1. **Scheduler**：检测到100ms周期到达
2. **Scheduler**：调用注册的周期性任务（ButtonLedController::run()）
3. **ButtonLedController**：调用simulateButtonPress()，模拟按钮按下
4. **ButtonLedController**：调用Rte_Read_ButtonState(bool&)，读取按钮状态
5. **RTE**：调用IoHwAb::ReadButton()，读取按钮状态
6. **IoHwAb**：调用Dio::read(uint8_t)，读取按钮引脚状态
7. **Dio**：返回按钮引脚状态
8. **IoHwAb**：返回按钮状态
9. **RTE**：返回按钮状态
10. **ButtonLedController**：调用processButtonState(bool)，处理按钮状态
11. **ButtonLedController**：调用Rte_Write_LedCommand(bool)，控制LED状态
12. **RTE**：调用IoHwAb::WriteLed(bool)，控制LED状态
13. **IoHwAb**：调用Dio::write(uint8_t, bool)，写入LED引脚状态
14. **Dio**：设置LED引脚状态
15. **ButtonLedController**：更新序列索引和周期计数

### 结束序列
1. **Main**：运行10个完整周期后，调用Scheduler::stop()
2. **Main**：程序退出

## 迁移注意事项
### 1. 硬件适配
- **Port Driver**：需要替换为实际MCU的引脚配置代码，使用寄存器操作来设置引脚方向和模式
- **Dio Driver**：需要替换为实际MCU的GPIO操作代码，使用寄存器操作来读写引脚状态
- **引脚映射**：需要根据实际硬件配置调整引脚映射，如按钮和LED的实际引脚号

### 2. 系统适配
- **Scheduler**：需要替换为实际MCU的定时器中断实现，使用硬件定时器来触发周期性任务
- **内存管理**：需要根据实际MCU的内存资源调整内存分配策略
- **时钟配置**：需要根据实际MCU的时钟系统调整tick的时间基准

### 3. 编译适配
- **编译器**：需要使用针对目标MCU的交叉编译器
- **CMake配置**：需要调整CMake配置以支持目标平台，包括编译器选项、链接选项等
- **依赖项**：需要确保所有依赖项都能在目标平台上正常工作

### 4. 测试验证
- **功能测试**：需要在实际硬件上测试按钮读取和LED控制功能
- **性能测试**：需要验证系统在实际硬件上的性能，包括响应时间、资源使用等
- **可靠性测试**：需要测试系统在不同条件下的可靠性，如温度变化、电压波动等

### 5. 其他注意事项
- **中断处理**：实际MCU上可能需要处理中断，需要确保中断处理函数的正确性
- **电源管理**：实际MCU上可能需要考虑电源管理，以降低功耗
- **故障检测**：实际MCU上可能需要添加故障检测和容错机制，以提高系统可靠性
- **实时性**：实际MCU上可能有更严格的实时性要求，需要确保系统能够满足这些要求
