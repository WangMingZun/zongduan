#pragma once
/**
 * @file Result.h
 * @brief 通用结果类型 - 用于函数返回成功或错误
 * 
 * 设计模式：Result/Either 模式
 * - 替代异常的错误处理方式
 * - 编译期检查错误
 * - 类型安全的返回值
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-12
 */

#include <string>
#include <variant>
#include <stdexcept>

namespace cs {

/**
 * @brief Result 模板类 - 表示操作的成功或失败
 * 
 * 使用示例：
 * ```cpp
 * // 成功情况
 * Result<int> result = Result<int>::Success(42);
 * if (result.IsSuccess()) {
 *     int value = result.GetValue();
 * }
 * 
 * // 失败情况
 * Result<int> result = Result<int>::Error("Something went wrong");
 * if (result.IsError()) {
 *     std::string error = result.GetErrorMessage();
 * }
 * ```
 * 
 * @tparam T 成功时返回的类型
 */
template<typename T>
class Result {
public:
    /**
     * @brief 创建成功结果
     * @param value 成功的值
     * @return Result<T> 成功结果
     */
    static Result<T> Success(const T& value) {
        return Result<T>(value);
    }
    
    /**
     * @brief 创建成功结果（无值）
     * @return Result<void> 成功结果
     */
    static Result<void> Success() {
        return Result<void>();
    }
    
    /**
     * @brief 创建错误结果
     * @param error 错误消息
     * @return Result<T> 错误结果
     */
    static Result<T> Error(const std::string& error) {
        return Result<T>(error);
    }
    
    /**
     * @brief 检查是否成功
     * @return true=成功，false=错误
     */
    bool IsSuccess() const {
        return std::holds_alternative<T>(data_);
    }
    
    /**
     * @brief 检查是否错误
     * @return true=错误，false=成功
     */
    bool IsError() const {
        return std::holds_alternative<std::string>(data_);
    }
    
    /**
     * @brief 获取成功的值
     * @return 成功的值
     * @throws std::runtime_error 如果是错误状态
     */
    T GetValue() const {
        if (IsError()) {
            throw std::runtime_error("Attempt to get value from error result: " + GetErrorMessage());
        }
        return std::get<T>(data_);
    }
    
    /**
     * @brief 获取错误消息
     * @return 错误消息
     * @throws std::runtime_error 如果是成功状态
     */
    std::string GetErrorMessage() const {
        if (IsSuccess()) {
            throw std::runtime_error("Attempt to get error from success result");
        }
        return std::get<std::string>(data_);
    }
    
    /**
     * @brief 获取值或默认值
     * @param default_value 默认值
     * @return 如果成功返回值，否则返回默认值
     */
    T ValueOr(const T& default_value) const {
        return IsSuccess() ? GetValue() : default_value;
    }
    
    /**
     * @brief 转换为布尔值（用于条件判断）
     * @return true=成功，false=错误
     */
    explicit operator bool() const {
        return IsSuccess();
    }
    
private:
    // 构造函数
    explicit Result(const T& value) : data_(value) {}
    explicit Result(const std::string& error) : data_(error) {}
    Result() {}  // void specialization
    
    // 数据存储：T 或 std::string（错误消息）
    std::variant<T, std::string> data_;
};

/**
 * @brief Result<void> 特化版本 - 用于不返回值的操作
 */
template<>
class Result<void> {
public:
    static Result<void> Success() {
        return Result<void>();
    }
    
    static Result<void> Error(const std::string& error) {
        return Result<void>(error);
    }
    
    bool IsSuccess() const {
        return !has_error_;
    }
    
    bool IsError() const {
        return has_error_;
    }
    
    std::string GetErrorMessage() const {
        return error_message_;
    }
    
    explicit operator bool() const {
        return IsSuccess();
    }
    
private:
    explicit Result() : has_error_(false) {}
    explicit Result(const std::string& error) 
        : has_error_(true), error_message_(error) {}
    
    bool has_error_;
    std::string error_message_;
};

} // namespace cs
