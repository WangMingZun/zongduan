#pragma once

#include <string>
#include <memory>

namespace cs {

class TaskScheduler {
public:
    static TaskScheduler& Instance();

    // Schedule a task with cron expression
    bool ScheduleCronTask(const std::string& taskId, const std::string& cronExpression, 
                          std::function<void()> taskFunction);
    
    // Schedule a task to run after a delay
    bool ScheduleDelayedTask(const std::string& taskId, int delaySeconds, std::function<void()> taskFunction);
    
    // Schedule a recurring task
    bool ScheduleRecurringTask(const std::string& taskId, int intervalSeconds, std::function<void()> taskFunction);
    
    // Cancel a scheduled task
    bool CancelTask(const std::string& taskId);
    
    // Start the scheduler
    void Start();
    
    // Stop the scheduler
    void Stop();
    
    bool IsRunning() const;

private:
    TaskScheduler();
    ~TaskScheduler();

    class Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace cs