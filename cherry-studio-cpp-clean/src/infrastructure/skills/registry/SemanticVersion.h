#pragma once
/**
 * @file SemanticVersion.h
 * @brief 语义化版本管理 - 遵循 SemVer 2.0.0 规范
 * 
 * 格式：MAJOR.MINOR.PATCH[-PRERELEASE][+BUILD]
 * 例如：1.2.3-alpha.1+build.123
 * 
 * 版本规则：
 * - MAJOR: 不兼容的 API 变更
 * - MINOR: 向后兼容的功能增加
 * - PATCH: 向后兼容的问题修复
 * - PRERELEASE: 预发布版本（alpha, beta, rc 等）
 * - BUILD: 构建元数据（不参与版本比较）
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-13
 */

#include <string>
#include <optional>
#include <compare>

namespace cs {

/**
 * @brief 语义化版本类
 * 
 * 使用示例：
 * ```cpp
 * SemanticVersion v1("1.0.0");
 * SemanticVersion v2("1.1.0");
 * 
 * if (v2 > v1) { /* true * / }
 * if (v1.IsCompatible(v2)) { /* true (minor 版本兼容) * / }
 * ```
 */
class SemanticVersion {
public:
    /**
     * @brief 默认构造函数
     * 创建版本 0.0.0
     */
    SemanticVersion() = default;
    
    /**
     * @brief 从字符串解析版本
     * @param version_str 版本字符串（格式：MAJOR.MINOR.PATCH[-PRERELEASE][+BUILD]）
     * @throws std::invalid_argument 如果格式不正确
     */
    explicit SemanticVersion(const std::string& version_str);
    
    /**
     * @brief 从数字构造版本
     * @param major 主版本号
     * @param minor 次版本号
     * @param patch 修订号
     * @param prerelease 预发布版本（可选）
     * @param build 构建元数据（可选）
     */
    SemanticVersion(int major, int minor, int patch, 
                   const std::string& prerelease = "",
                   const std::string& build = "");
    
    // Getter
    int GetMajor() const { return major_; }
    int GetMinor() const { return minor_; }
    int GetPatch() const { return patch_; }
    const std::string& GetPrerelease() const { return prerelease_; }
    const std::string& GetBuild() const { return build_; }
    
    /**
     * @brief 转换为字符串
     * @return 版本字符串（格式：MAJOR.MINOR.PATCH[-PRERELEASE][+BUILD]）
     */
    std::string ToString() const;
    
    /**
     * @brief 从字符串解析版本
     * @param version_str 版本字符串
     * @return 解析成功返回版本对象，失败返回 std::nullopt
     */
    static std::optional<SemanticVersion> Parse(const std::string& version_str);
    
    /**
     * @brief 检查版本兼容性
     * 
     * 兼容性规则：
     * - 主版本相同则兼容（0.x.y 特殊处理）
     * - 主版本为 0 时，次版本相同则兼容
     * 
     * @param other 另一个版本
     * @return true=兼容，false=不兼容
     */
    bool IsCompatible(const SemanticVersion& other) const;
    
    /**
     * @brief 检查是否满足版本约束
     * 
     * 约束格式：
     * - ">=1.0.0" : 大于等于 1.0.0
     * - "<2.0.0"  : 小于 2.0.0
     * - "^1.2.3"  : 兼容 1.2.3（>=1.2.3 <2.0.0）
     * - "~1.2.3"  : 近似 1.2.3（>=1.2.3 <1.3.0）
     * - "1.2.3"   : 精确匹配
     * 
     * @param constraint 版本约束字符串
     * @return true=满足约束，false=不满足
     */
    bool Satisfies(const std::string& constraint) const;
    
    /**
     * @brief 比较运算符
     */
    std::strong_ordering operator<=>(const SemanticVersion& other) const;
    bool operator==(const SemanticVersion& other) const = default;
    
private:
    int major_{0};
    int minor_{0};
    int patch_{0};
    std::string prerelease_;
    std::string build_;  // 不参与版本比较
    
    /**
     * @brief 验证版本号有效性
     */
    bool Validate() const;
    
    /**
     * @brief 比较预发布版本
     */
    static std::strong_ordering ComparePrerelease(
        const std::string& a, 
        const std::string& b);
};

/**
 * @brief 版本约束类
 * 
 * 用于检查和验证版本约束
 */
class VersionConstraint {
public:
    /**
     * @brief 从约束字符串创建
     * @param constraint 约束字符串（如 ">=1.0.0", "^1.2.3"）
     * @return 约束对象
     */
    static VersionConstraint Parse(const std::string& constraint);
    
    /**
     * @brief 检查版本是否满足约束
     * @param version 待检查的版本
     * @return true=满足约束
     */
    bool Check(const SemanticVersion& version) const;
    
private:
    enum class Operator {
        Exact,      // =
        GreaterEq,  // >=
        LessEq,     // <=
        Greater,    // >
        Less,       // <
        Caret,      // ^ (兼容)
        Tilde       // ~ (近似)
    };
    
    Operator op_{Operator::Exact};
    SemanticVersion version_;
};

} // namespace cs
