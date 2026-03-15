#pragma once
/**
 * @file SkillDescriptor.h
 * @brief 技能描述符 - 用于技能的序列化、注册和发现
 * 
 * 包含了技能的所有元数据信息，支持 JSON 序列化
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-12
 */

#include "infrastructure/skills/ISkill.h"
#include <nlohmann/json.hpp>
#include <vector>

namespace cs {

/**
 * @brief 资源需求定义
 */
struct ResourceRequirements {
    int cpu_cores_min{1};           // 最少 CPU 核心数
    int cpu_cores_max{4};           // 最多 CPU 核心数
    int memory_mb_min{256};         // 最少内存（MB）
    int memory_mb_max{2048};        // 最多内存（MB）
    bool gpu_required{false};       // 是否需要 GPU
    int gpu_memory_mb{0};           // GPU 显存需求（MB）
    bool network_required{false};   // 是否需要网络
    std::vector<std::string> required_extensions;  // 需要的扩展库
    
    nlohmann::json ToJson() const {
        nlohmann::json j;
        j["cpu_cores_min"] = cpu_cores_min;
        j["cpu_cores_max"] = cpu_cores_max;
        j["memory_mb_min"] = memory_mb_min;
        j["memory_mb_max"] = memory_mb_max;
        j["gpu_required"] = gpu_required;
        j["gpu_memory_mb"] = gpu_memory_mb;
        j["network_required"] = network_required;
        j["required_extensions"] = required_extensions;
        return j;
    }
    
    static ResourceRequirements FromJson(const nlohmann::json& j) {
        ResourceRequirements req;
        req.cpu_cores_min = j.value("cpu_cores_min", 1);
        req.cpu_cores_max = j.value("cpu_cores_max", 4);
        req.memory_mb_min = j.value("memory_mb_min", 256);
        req.memory_mb_max = j.value("memory_mb_max", 2048);
        req.gpu_required = j.value("gpu_required", false);
        req.gpu_memory_mb = j.value("gpu_memory_mb", 0);
        req.network_required = j.value("network_required", false);
        if (j.contains("required_extensions")) {
            req.required_extensions = j["required_extensions"].get<std::vector<std::string>>();
        }
        return req;
    }
};

/**
 * @brief 权限声明定义
 */
struct PermissionSet {
    bool allow_network{false};              // 允许网络访问
    bool allow_file_system{false};          // 允许文件系统访问
    bool allow_execute{false};              // 允许执行外部程序
    bool allow_environment{false};          // 允许访问环境变量
    std::vector<std::string> allowed_paths; // 允许访问的路径白名单
    std::vector<std::string> denied_paths;  // 禁止访问的路径黑名单
    
    nlohmann::json ToJson() const {
        nlohmann::json j;
        j["allow_network"] = allow_network;
        j["allow_file_system"] = allow_file_system;
        j["allow_execute"] = allow_execute;
        j["allow_environment"] = allow_environment;
        j["allowed_paths"] = allowed_paths;
        j["denied_paths"] = denied_paths;
        return j;
    }
    
    static PermissionSet FromJson(const nlohmann::json& j) {
        PermissionSet perm;
        perm.allow_network = j.value("allow_network", false);
        perm.allow_file_system = j.value("allow_file_system", false);
        perm.allow_execute = j.value("allow_execute", false);
        perm.allow_environment = j.value("allow_environment", false);
        if (j.contains("allowed_paths")) {
            perm.allowed_paths = j["allowed_paths"].get<std::vector<std::string>>();
        }
        if (j.contains("denied_paths")) {
            perm.denied_paths = j["denied_paths"].get<std::vector<std::string>>();
        }
        return perm;
    }
};

/**
 * @brief 输入/输出参数定义
 */
struct ParameterDefinition {
    std::string name;                 // 参数名称
    std::string type;                 // 参数类型 (string, number, boolean, array, object, binary)
    bool required{true};              // 是否必需
    std::string description;          // 参数描述
    nlohmann::json schema;            // JSON Schema 定义
    std::optional<nlohmann::json> default_value;  // 默认值
    std::vector<nlohmann::json> examples;  // 示例值
    
    nlohmann::json ToJson() const {
        nlohmann::json j;
        j["name"] = name;
        j["type"] = type;
        j["required"] = required;
        j["description"] = description;
        j["schema"] = schema;
        if (default_value.has_value()) {
            j["default"] = default_value.value();
        }
        j["examples"] = examples;
        return j;
    }
    
    static ParameterDefinition FromJson(const nlohmann::json& j) {
        ParameterDefinition param;
        param.name = j.value("name", "");
        param.type = j.value("type", "string");
        param.required = j.value("required", true);
        param.description = j.value("description", "");
        param.schema = j.value("schema", nlohmann::json::object());
        if (j.contains("default")) {
            param.default_value = j["default"];
        }
        if (j.contains("examples")) {
            param.examples = j["examples"].get<std::vector<nlohmann::json>>();
        }
        return param;
    }
};

/**
 * @brief 技能描述符 - 完整描述一个技能的所有元数据
 * 
 * 用途：
 * 1. 技能注册到注册中心
 * 2. 技能发现和搜索
 * 3. 技能序列化存储
 * 4. 技能配置管理
 */
class SkillDescriptor {
private:
    std::string skill_id_;              // 唯一标识符
    std::string name_;                  // 技能名称
    std::string description_;           // 技能描述
    std::string version_;               // 版本号
    std::string author_;                // 作者/组织
    std::string license_;               // 许可证
    std::string entry_point_;           // 入口函数/文件路径
    std::string runtime_;               // 运行时类型 (python/node/cpp/binary/native)
    
    // 巧手模式专用
    double min_accuracy_{0.95};         // 最小精度
    int max_latency_ms_{1000};          // 最大延迟（毫秒）
    bool require_confidence_{true};     // 要求置信度
    
    // 输入输出定义
    std::vector<ParameterDefinition> input_params_;   // 输入参数
    std::vector<ParameterDefinition> output_params_;  // 输出参数
    
    // 资源和权限
    ResourceRequirements resources_;    // 资源需求
    PermissionSet permissions_;         // 权限声明
    
    // 依赖关系
    std::vector<std::string> dependencies_;  // 依赖的技能列表
    std::vector<std::string> tags_;          // 标签（用于搜索分类）
    
    // 元数据
    nlohmann::json metadata_;           // 额外元数据
    
public:
    // Getter/Setter
    const std::string& GetSkillId() const { return skill_id_; }
    void SetSkillId(const std::string& id) { skill_id_ = id; }
    
    const std::string& GetName() const { return name_; }
    void SetName(const std::string& name) { name_ = name; }
    
    const std::string& GetDescription() const { return description_; }
    void SetDescription(const std::string& desc) { description_ = desc; }
    
    const std::string& GetVersion() const { return version_; }
    void SetVersion(const std::string& ver) { version_ = ver; }
    
    const std::string& GetAuthor() const { return author_; }
    void SetAuthor(const std::string& author) { author_ = author; }
    
    const std::string& GetLicense() const { return license_; }
    void SetLicense(const std::string& lic) { license_ = lic; }
    
    const std::string& GetEntryPoint() const { return entry_point_; }
    void SetEntryPoint(const std::string& entry) { entry_point_ = entry; }
    
    const std::string& GetRuntime() const { return runtime_; }
    void SetRuntime(const std::string& runtime) { runtime_ = runtime; }
    
    double GetMinAccuracy() const { return min_accuracy_; }
    void SetMinAccuracy(double acc) { min_accuracy_ = acc; }
    
    int GetMaxLatencyMs() const { return max_latency_ms_; }
    void SetMaxLatencyMs(int latency) { max_latency_ms_ = latency; }
    
    bool RequireConfidence() const { return require_confidence_; }
    void SetRequireConfidence(bool req) { require_confidence_ = req; }
    
    const std::vector<ParameterDefinition>& GetInputParams() const { return input_params_; }
    void AddInputParam(const ParameterDefinition& param) { input_params_.push_back(param); }
    
    const std::vector<ParameterDefinition>& GetOutputParams() const { return output_params_; }
    void AddOutputParam(const ParameterDefinition& param) { output_params_.push_back(param); }
    
    const ResourceRequirements& GetResources() const { return resources_; }
    void SetResources(const ResourceRequirements& res) { resources_ = res; }
    
    const PermissionSet& GetPermissions() const { return permissions_; }
    void SetPermissions(const PermissionSet& perm) { permissions_ = perm; }
    
    const std::vector<std::string>& GetDependencies() const { return dependencies_; }
    void AddDependency(const std::string& dep) { dependencies_.push_back(dep); }
    
    const std::vector<std::string>& GetTags() const { return tags_; }
    void AddTag(const std::string& tag) { tags_.push_back(tag); }
    
    // JSON 序列化
    nlohmann::json ToJson() const {
        nlohmann::json j;
        j["skill_id"] = skill_id_;
        j["name"] = name_;
        j["description"] = description_;
        j["version"] = version_;
        j["author"] = author_;
        j["license"] = license_;
        j["entry_point"] = entry_point_;
        j["runtime"] = runtime_;
        
        // 巧手模式配置
        j["quality_requirements"] = {
            {"min_accuracy", min_accuracy_},
            {"max_latency_ms", max_latency_ms_},
            {"require_confidence", require_confidence_}
        };
        
        // 输入输出参数
        nlohmann::json input_array = nlohmann::json::array();
        for (const auto& param : input_params_) {
            input_array.push_back(param.ToJson());
        }
        j["input_parameters"] = input_array;
        
        nlohmann::json output_array = nlohmann::json::array();
        for (const auto& param : output_params_) {
            output_array.push_back(param.ToJson());
        }
        j["output_parameters"] = output_array;
        
        // 资源和权限
        j["resources"] = resources_.ToJson();
        j["permissions"] = permissions_.ToJson();
        
        // 依赖和标签
        j["dependencies"] = dependencies_;
        j["tags"] = tags_;
        
        // 额外元数据
        j["metadata"] = metadata_;
        
        return j;
    }
    
    // JSON 反序列化
    static SkillDescriptor FromJson(const nlohmann::json& j) {
        SkillDescriptor desc;
        desc.skill_id_ = j.value("skill_id", "");
        desc.name_ = j.value("name", "");
        desc.description_ = j.value("description", "");
        desc.version_ = j.value("version", "1.0.0");
        desc.author_ = j.value("author", "");
        desc.license_ = j.value("license", "");
        desc.entry_point_ = j.value("entry_point", "");
        desc.runtime_ = j.value("runtime", "native");
        
        // 巧手模式配置
        if (j.contains("quality_requirements")) {
            const auto& qr = j["quality_requirements"];
            desc.min_accuracy_ = qr.value("min_accuracy", 0.95);
            desc.max_latency_ms_ = qr.value("max_latency_ms", 1000);
            desc.require_confidence_ = qr.value("require_confidence", true);
        }
        
        // 输入参数
        if (j.contains("input_parameters")) {
            for (const auto& param : j["input_parameters"]) {
                desc.input_params_.push_back(ParameterDefinition::FromJson(param));
            }
        }
        
        // 输出参数
        if (j.contains("output_parameters")) {
            for (const auto& param : j["output_parameters"]) {
                desc.output_params_.push_back(ParameterDefinition::FromJson(param));
            }
        }
        
        // 资源需求
        if (j.contains("resources")) {
            desc.resources_ = ResourceRequirements::FromJson(j["resources"]);
        }
        
        // 权限声明
        if (j.contains("permissions")) {
            desc.permissions_ = PermissionSet::FromJson(j["permissions"]);
        }
        
        // 依赖关系
        if (j.contains("dependencies")) {
            desc.dependencies_ = j["dependencies"].get<std::vector<std::string>>();
        }
        
        // 标签
        if (j.contains("tags")) {
            desc.tags_ = j["tags"].get<std::vector<std::string>>();
        }
        
        // 元数据
        if (j.contains("metadata")) {
            desc.metadata_ = j["metadata"];
        }
        
        return desc;
    }
    
    // 从技能实例创建描述符
    static SkillDescriptor FromSkill(const ISkill& skill) {
        SkillDescriptor desc;
        desc.skill_id_ = skill.GetId();
        desc.name_ = skill.GetName();
        desc.description_ = skill.GetDescription();
        desc.version_ = skill.GetVersion();
        desc.runtime_ = "native";  // C++ 原生技能
        return desc;
    }
    
    // 验证描述符的完整性
    Result<void> Validate() const {
        if (skill_id_.empty()) {
            return Result<void>::Error("skill_id 不能为空");
        }
        if (name_.empty()) {
            return Result<void>::Error("name 不能为空");
        }
        if (entry_point_.empty() && runtime_ != "native") {
            return Result<void>::Error("entry_point 不能为空");
        }
        if (min_accuracy_ < 0.0 || min_accuracy_ > 1.0) {
            return Result<void>::Error("min_accuracy 必须在 0-1 之间");
        }
        if (max_latency_ms_ <= 0) {
            return Result<void>::Error("max_latency_ms 必须大于 0");
        }
        return Result<void>::Success();
    }
};

} // namespace cs

// 为 nlohmann::json 添加 ADL 支持
namespace nlohmann {
    template<>
    struct adl_serializer<cs::SkillDescriptor> {
        static void to_json(json& j, const cs::SkillDescriptor& desc) {
            j = desc.ToJson();
        }
        
        static void from_json(const json& j, cs::SkillDescriptor& desc) {
            desc = cs::SkillDescriptor::FromJson(j);
        }
    };
}
