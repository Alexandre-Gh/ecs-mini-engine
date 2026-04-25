/*
** EPITECH PROJECT, 2024
** ComponentManager
** File description:
** Component Manager
*/

#include "MetrixPlugin.hpp"

#include <string>
#include <sstream>

#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#include <psapi.h>
#include <sstream>

std::string GetSystemUsageInfo() {
    // Memory usage
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(MEMORYSTATUSEX);
    GlobalMemoryStatusEx(&memInfo);
    DWORDLONG totalPhysMem = memInfo.ullTotalPhys;
    DWORDLONG physMemUsed = totalPhysMem - memInfo.ullAvailPhys;

    // CPU usage
    static FILETIME prevIdleTime = {}, prevKernelTime = {}, prevUserTime = {};
    FILETIME idleTime, kernelTime, userTime;
    double cpuUsage = 0.0;

    if (GetSystemTimes(&idleTime, &kernelTime, &userTime)) {
        ULONGLONG idleDiff = (idleTime.dwLowDateTime - prevIdleTime.dwLowDateTime) +
                             ((idleTime.dwHighDateTime - prevIdleTime.dwHighDateTime) << 32);
        ULONGLONG kernelDiff = (kernelTime.dwLowDateTime - prevKernelTime.dwLowDateTime) +
                               ((kernelTime.dwHighDateTime - prevKernelTime.dwHighDateTime) << 32);
        ULONGLONG userDiff = (userTime.dwLowDateTime - prevUserTime.dwLowDateTime) +
                             ((userTime.dwHighDateTime - prevUserTime.dwHighDateTime) << 32);

        ULONGLONG totalDiff = kernelDiff + userDiff;
        if (totalDiff > 0) {
            cpuUsage = (1.0 - static_cast<double>(idleDiff) / totalDiff) * 100.0;
        }

        prevIdleTime = idleTime;
        prevKernelTime = kernelTime;
        prevUserTime = userTime;
    }

    // Format output
    std::ostringstream oss;
    oss << "CPU: " << static_cast<int>(cpuUsage) << " %\n"
        << "Memory: " << physMemUsed / (1024 * 1024) << " MB / "
        << totalPhysMem / (1024 * 1024) << " MB";
    return oss.str();
}
#else
#include <fstream>
#include <sstream>
#include <thread>
#include <unistd.h>

std::string GetSystemUsageInfo() {
    // Memory usage
    std::ifstream memInfoFile("/proc/meminfo");
    std::string line;
    unsigned long memTotal = 0, memAvailable = 0;

    if (memInfoFile.is_open()) {
        while (std::getline(memInfoFile, line)) {
            std::istringstream iss(line);
            std::string key;
            unsigned long value;
            std::string unit;
            iss >> key >> value >> unit;
            if (key == "MemTotal:") memTotal = value;
            if (key == "MemAvailable:") memAvailable = value;
        }
    }
    unsigned long memUsed = memTotal - memAvailable;

    // CPU usage
    static unsigned long long prevIdle = 0, prevTotal = 0;
    unsigned long long idle = 0, total = 0;
    double cpuUsage = 0.0;

    std::ifstream statFile("/proc/stat");
    if (statFile.is_open() && std::getline(statFile, line)) {
        std::istringstream iss(line);
        std::string cpu;
        unsigned long user, nice, system, idleTime, iowait, irq, softirq;
        iss >> cpu >> user >> nice >> system >> idleTime >> iowait >> irq >> softirq;

        idle = idleTime + iowait;
        total = user + nice + system + idle + irq + softirq;

        unsigned long long totalDiff = total - prevTotal;
        unsigned long long idleDiff = idle - prevIdle;

        if (totalDiff > 0) {
            cpuUsage = (1.0 - static_cast<double>(idleDiff) / totalDiff) * 100.0;
        }

        prevIdle = idle;
        prevTotal = total;
    }

    // Format output
    std::ostringstream oss;
    oss << "CPU: " << static_cast<int>(cpuUsage) << " %\n"
        << "Memory: " << memUsed / 1024 << " MB / " << memTotal / 1024 << " MB";
    return oss.str();
}
#endif


extern "C" ECS::MetrixPlugin *createSystem()
{
    return new ECS::MetrixPlugin();
}

void ECS::MetrixPlugin::update(ECS::Registry &R, double dt)
{
    if (this->_window == nullptr) {
        return;
    }
    if (this->_window->isKeyPressed(ECS::Key::LControl) && this->_window->isKeyJustPressed(ECS::Key::LShift)) {
        this->_active = !this->_active;
    }
    if (!this->_active) {
        return;
    }
    auto currentTime = std::chrono::high_resolution_clock::now();
    this->_frameCount++;
    // Calculate elapsed time since last FPS calculation
    std::chrono::duration<double> elapsed = currentTime - this->_lastTime;
    if (elapsed.count() >= 1.0) { // Update FPS every second
        this->_fps = this->_frameCount / elapsed.count();
        this->_frameCount = 0; // Reset frame count
        this->_lastTime = currentTime; // Reset the timer
    }

    ECS::Vector2Df pos = this->_window->getCamera()->getPosition();
    // Fetch and draw system usage information
    std::string systemInfo = GetSystemUsageInfo();
    systemInfo += "\nPosition: X=" + std::to_string((int)pos.x) + " | Y=" + std::to_string((int)pos.y);
    systemInfo += "\nFPS=" + std::to_string(this->_fps);
    pos.x -= this->_window->getSize().x / 2;
    pos.y -= this->_window->getSize().y / 2;
    // Draw FPS information
    this->_window->drawText("Debug Info", 32, pos);
    pos.y += 40;
    this->_window->drawText(systemInfo, 24, pos); // Display below "FPS"
    pos.y += 120;
    this->_window->drawText("Entity Number: " + std::to_string(R.getAllEntities().size()), 24, pos); // Display below "FPS"
}
