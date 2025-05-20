#include "RealSimulationInterface.hpp"
#include <iostream>
#include <chrono>

RealSimulationInterface::RealSimulationInterface()
    : running(false)
{
    // 初始化状态
    currentState.isPaused = true;
    currentState.speed = SimulationSpeed::SPEED_1X;
    currentState.simulationTime = 0.0f;
    currentState.vehicleCount = 0;
    currentState.completedTaskCount = 0;
    currentState.pendingTaskCount = 0;

    // 启动通信线程
    startCommunicationThread();
}

RealSimulationInterface::~RealSimulationInterface()
{
    stopCommunicationThread();
    disconnectFromBackend();
}

void RealSimulationInterface::startCommunicationThread()
{
    running = true;
    communicationThread = std::thread(&RealSimulationInterface::communicationLoop, this);
}

void RealSimulationInterface::stopCommunicationThread()
{
    running = false;
    if (communicationThread.joinable())
    {
        communicationThread.join();
    }
}

void RealSimulationInterface::communicationLoop()
{
    while (running)
    {
        // 处理命令队列
        {
            std::lock_guard<std::mutex> lock(queueMutex);
            while (!commandQueue.empty())
            {
                auto command = commandQueue.front();
                commandQueue.pop();
                command();
            }
        }

        // 更新状态
        if (!currentState.isPaused)
        {
            std::lock_guard<std::mutex> lock(stateMutex);
            // TODO: 从后端获取最新状态
            // 这里需要实现与后端的实际通信

            // 触发回调
            if (stateCallback)
            {
                stateCallback(currentState);
            }
            if (vehicleCallback)
            {
                vehicleCallback(vehicleStates);
            }
            if (deviceCallback)
            {
                deviceCallback(deviceStates);
            }
        }

        // 控制更新频率
        std::this_thread::sleep_for(std::chrono::milliseconds(16)); // ~60fps
    }
}

SimulationState RealSimulationInterface::getSimulationState() const
{
    std::lock_guard<std::mutex> lock(stateMutex);
    return currentState;
}

std::vector<VehicleState> RealSimulationInterface::getVehicleStates() const
{
    std::lock_guard<std::mutex> lock(stateMutex);
    return vehicleStates;
}

std::vector<DeviceState> RealSimulationInterface::getDeviceStates() const
{
    std::lock_guard<std::mutex> lock(stateMutex);
    return deviceStates;
}

void RealSimulationInterface::setSimulationSpeed(SimulationSpeed speed)
{
    std::lock_guard<std::mutex> lock(queueMutex);
    commandQueue.push([this, speed]()
                      {
                          std::lock_guard<std::mutex> stateLock(stateMutex);
                          currentState.speed = speed;
                          // TODO: 通知后端更新速度
                      });
}

void RealSimulationInterface::pauseSimulation()
{
    std::lock_guard<std::mutex> lock(queueMutex);
    commandQueue.push([this]()
                      {
                          std::lock_guard<std::mutex> stateLock(stateMutex);
                          currentState.isPaused = true;
                          // TODO: 通知后端暂停
                      });
}

void RealSimulationInterface::resumeSimulation()
{
    std::lock_guard<std::mutex> lock(queueMutex);
    commandQueue.push([this]()
                      {
                          std::lock_guard<std::mutex> stateLock(stateMutex);
                          currentState.isPaused = false;
                          // TODO: 通知后端继续
                      });
}

void RealSimulationInterface::resetSimulation()
{
    std::lock_guard<std::mutex> lock(queueMutex);
    commandQueue.push([this]()
                      {
                          std::lock_guard<std::mutex> stateLock(stateMutex);
                          // 重置状态
                          currentState.isPaused = true;
                          currentState.speed = SimulationSpeed::SPEED_1X;
                          currentState.simulationTime = 0.0f;
                          currentState.vehicleCount = 0;
                          currentState.completedTaskCount = 0;
                          currentState.pendingTaskCount = 0;
                          vehicleStates.clear();
                          deviceStates.clear();
                          // TODO: 通知后端重置
                      });
}

void RealSimulationInterface::registerStateUpdateCallback(StateUpdateCallback callback)
{
    stateCallback = callback;
}

void RealSimulationInterface::registerVehicleUpdateCallback(VehicleUpdateCallback callback)
{
    vehicleCallback = callback;
}

void RealSimulationInterface::registerDeviceUpdateCallback(DeviceUpdateCallback callback)
{
    deviceCallback = callback;
}

VehicleState RealSimulationInterface::getVehicleState(int vehicleId) const
{
    std::lock_guard<std::mutex> lock(stateMutex);
    for (const auto &state : vehicleStates)
    {
        if (state.id == vehicleId)
        {
            return state;
        }
    }
    return VehicleState(); // 返回默认状态
}

DeviceState RealSimulationInterface::getDeviceState(int deviceId) const
{
    std::lock_guard<std::mutex> lock(stateMutex);
    for (const auto &state : deviceStates)
    {
        if (state.id == deviceId)
        {
            return state;
        }
    }
    return DeviceState(); // 返回默认状态
}

void RealSimulationInterface::connectToBackend()
{
    // TODO: 实现与后端的连接
    std::cout << "Connecting to backend..." << std::endl;
}

void RealSimulationInterface::disconnectFromBackend()
{
    // TODO: 实现与后端的断开连接
    std::cout << "Disconnecting from backend..." << std::endl;
}