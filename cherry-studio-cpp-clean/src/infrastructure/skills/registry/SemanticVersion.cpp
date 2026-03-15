/**
 * @file SemanticVersion.cpp
 * @brief 语义化版本管理实现
 */

#include "infrastructure/skills/registry/SemanticVersion.h"
#include <regex>
#include <algorithm>

namespace cs {

// ============================================================================
// SemanticVersion 实现
// ============================================================================

SemanticVersion::SemanticVersion(const std::string& version_str) {
    auto parsed = Parse(version_str);
    if (!parsed) {
        throw std::invalid_argument("Invalid version string: " + version_str);
    }
    *this = *parsed;
}

SemanticVersion::SemanticVersion(int major, int minor, int patch,
                                 const std::string& prerelease,
                                 const std::string& build)
    : major_(major), minor_(minor), patch_(patch),
      prerelease_(prerelease), build_(build) {
    if (!Validate()) {
        throw std::invalid_argument("Invalid version components");
    }
}

std::string SemanticVersion::ToString() const {
    std::string result = std::to_string(major_) + "." + 
                        std::to_string(minor_) + "." + 
                        std::to_string(patch_);
    
    if (!prerelease_.empty()) {
        result += "-" + prerelease_;
    }
    
    if (!build_.empty()) {
        result += "+" + build_;
    }
    
    return result;
}

std::optional<SemanticVersion> SemanticVersion::Parse(const std::string& version_str) {
    // SemVer 正则表达式
    static const std::regex semver_regex(
        R"(^(0|[1-9]\d*)\.(0|[1-9]\d*)\.(0|[1-9]\d*)"
        R"((?:-((?:0|[1-9]\d*|\d*[a-zA-Z-][0-9a-zA-Z-]*)"
        R"((?:\.(?:0|[1-9]\d*|\d*[a-zA-Z-][0-9a-zA-Z-]*))*))?)"
        R"((?:\+([0-9a-zA-Z-]+(?:\.[0-9a-zA-Z-]+)*))?$)"
    );
    
    std::smatch match;
    if (!std::regex_match(version_str, match, semver_regex)) {
        return std::nullopt;
    }
    
    try {
        int major = std::stoi(match[1].str());
        int minor = std::stoi(match[2].str());
        int patch = std::stoi(match[3].str());
        std::string prerelease = match[4].str();
        std::string build = match[5].str();
        
        return SemanticVersion(major, minor, patch, prerelease, build);
    } catch (...) {
        return std::nullopt;
    }
}

bool SemanticVersion::IsCompatible(const SemanticVersion& other) const {
    // 主版本为 0 时特殊处理
    if (major_ == 0 || other.major_ == 0) {
        return major_ == other.major_ && minor_ == other.minor_;
    }
    
    // 主版本相同则兼容
    return major_ == other.major_;
}

bool SemanticVersion::Satisfies(const std::string& constraint) const {
    auto vc = VersionConstraint::Parse(constraint);
    return vc.Check(*this);
}

std::strong_ordering SemanticVersion::operator<=>(const SemanticVersion& other) const {
    // 比较主版本
    if (major_ != other.major_) {
        return major_ <=> other.major_;
    }
    
    // 比较次版本
    if (minor_ != other.minor_) {
        return minor_ <=> other.minor_;
    }
    
    // 比较修订版本
    if (patch_ != other.patch_) {
        return patch_ <=> other.patch_;
    }
    
    // 比较预发布版本（有预发布版本号的小于正式版）
    if (prerelease_.empty() && other.prerelease_.empty()) {
        return std::strong_ordering::equal;
    }
    if (prerelease_.empty()) {
        return std::strong_ordering::greater;  // 正式版 > 预发布版
    }
    if (other.prerelease_.empty()) {
        return std::strong_ordering::less;  // 预发布版 < 正式版
    }
    
    return ComparePrerelease(prerelease_, other.prerelease_);
}

bool SemanticVersion::Validate() const {
    return major_ >= 0 && minor_ >= 0 && patch_ >= 0;
}

std::strong_ordering SemanticVersion::ComparePrerelease(
    const std::string& a, const std::string& b) {
    if (a == b) return std::strong_ordering::equal;
    if (a < b) return std::strong_ordering::less;
    return std::strong_ordering::greater;
}

// ============================================================================
// VersionConstraint 实现
// ============================================================================

VersionConstraint VersionConstraint::Parse(const std::string& constraint) {
    VersionConstraint result;
    
    // 去除空格
    std::string trimmed = constraint;
    trimmed.erase(0, trimmed.find_first_not_of(" \t\n\r"));
    trimmed.erase(trimmed.find_last_not_of(" \t\n\r") + 1);
    
    if (trimmed.empty()) {
        return result;
    }
    
    // 解析操作符
    if (trimmed.substr(0, 2) == ">=") {
        result.op_ = Operator::GreaterEq;
        trimmed = trimmed.substr(2);
    } else if (trimmed.substr(0, 2) == "<=") {
        result.op_ = Operator::LessEq;
        trimmed = trimmed.substr(2);
    } else if (trimmed[0] == '>') {
        result.op_ = Operator::Greater;
        trimmed = trimmed.substr(1);
    } else if (trimmed[0] == '<') {
        result.op_ = Operator::Less;
        trimmed = trimmed.substr(1);
    } else if (trimmed[0] == '^') {
        result.op_ = Operator::Caret;
        trimmed = trimmed.substr(1);
    } else if (trimmed[0] == '~') {
        result.op_ = Operator::Tilde;
        trimmed = trimmed.substr(1);
    } else if (trimmed[0] == '=') {
        result.op_ = Operator::Exact;
        trimmed = trimmed.substr(1);
    }
    
    // 解析版本号
    auto version = SemanticVersion::Parse(trimmed);
    if (version) {
        result.version_ = *version;
    }
    
    return result;
}

bool VersionConstraint::Check(const SemanticVersion& version) const {
    switch (op_) {
        case Operator::Exact:
            return version == version_;
            
        case Operator::GreaterEq:
            return version >= version_;
            
        case Operator::LessEq:
            return version <= version_;
            
        case Operator::Greater:
            return version > version_;
            
        case Operator::Less:
            return version < version_;
            
        case Operator::Caret: {
            // ^1.2.3 => >=1.2.3 <2.0.0
            if (version < version_) return false;
            SemanticVersion upper(version_.GetMajor() + 1, 0, 0);
            return version < upper;
        }
        
        case Operator::Tilde: {
            // ~1.2.3 => >=1.2.3 <1.3.0
            if (version < version_) return false;
            SemanticVersion upper(version_.GetMajor(), version_.GetMinor() + 1, 0);
            return version < upper;
        }
    }
    
    return false;
}

} // namespace cs
