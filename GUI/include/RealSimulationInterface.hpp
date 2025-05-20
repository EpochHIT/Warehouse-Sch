#ifndef REAL_SIMULATION_INTERFACE_HPP
#define REAL_SIMULATION_INTERFACE_HPP

#include "SimulationInterface.hpp"
#include <memory>
#include <mutex>
#include <thread>
#include <queue>
#include <atomic>

/**
 * @class RealSimulationInterface
 * @brief 实现与后端实际通信的仿真接口类
 */
class RealSimulationInterface : public SimulationInterface
{
public:
    RealSimulationInterface();
    ~RealSimulationInterface();

    // 实现基类的纯虚函数
    SimulationState getSimulationState() const override;
    std::vector<VehicleState> getVehicleStates() const override;
    std::vector<DeviceState> getDeviceStates() const override;
    void setSimulationSpeed(SimulationSpeed speed) override;
    void pauseSimulation() override;
    void resumeSimulation() override;
    void resetSimulation() override;
    void registerStateUpdateCallback(StateUpdateCallback callback) override;
    void registerVehicleUpdateCallback(VehicleUpdateCallback callback) override;
    void registerDeviceUpdateCallback(DeviceUpdateCallback callback) override;
    VehicleState getVehicleState(int vehicleId) const override;
    DeviceState getDeviceState(int deviceId) const override;

private:
    // 通信相关
    void connectToBackend();
    void disconnectFromBackend();
    void startCommunicationThread();
    void stopCommunicationThread();
    void communicationLoop();

    // 状态管理
    mutable std::mutex stateMutex;
    SimulationState currentState;
    std::vector<VehicleState> vehicleStates;
    std::vector<DeviceState> deviceStates;

    // 回调函数
    StateUpdateCallback stateCallback;
    VehicleUpdateCallback vehicleCallback;
    DeviceUpdateCallback deviceCallback;

    // 通信线程
    std::atomic<bool> running;
    std::thread communicationThread;

    // 通信队列
    std::queue<std::function<void()>> commandQueue;
    std::mutex queueMutex;
};

#endif // REAL_SIMULATION_INTERFACE_HPP