/**
 * @file SkillRuntimeFactory.cpp
 * @brief 技能运行时工厂 - 统一创建和管理运行时实例
 * 
 * 工厂模式实现：
 * - 根据运行时类型自动创建对应实例
 * - 支持运行时池化和复用
 * - 提供统一的配置接口
 * 
 * @author Cherry Studio C++ Team
 * @date 2026-03-12
 */

#include "infrastructure/skills/runtimes/ISkillRuntime.h"
#include "infrastructure/skills/runtimes/PythonSkillRuntime.h"
#include "infrastructure/skills/runtimes/NodeSkillRuntime.h"
#include <map>
#include <functional>

namespace cs {

/**
 * @brief 运行时工厂实现类
 */
class SkillRuntimeFactoryImpl : public ISkillRuntimeFactory {
public:
    using CreatorFunc = std::function<SkillRuntimePtr()>;
    
    void RegisterCreator(RuntimeType type, CreatorFunc creator) {
        creators_[type] = creator;
    }
    
    SkillRuntimePtr CreateRuntime(RuntimeType type) override {
        auto it = creators_.find(type);
        if (it != creators_.end()) {
            return it->second();
        }
        
        // 默认返回 Python 运行时
        CS_LOG_WARN("SkillRuntimeFactory", 
                   "Unknown runtime type, defaulting to PYTHON");
        return std::make_shared<PythonSkillRuntime>();
    }
    
private:
    std::map<RuntimeType, CreatorFunc> creators_;
};

// 全局工厂实例
static std::shared_ptr<ISkillRuntimeFactory> g_factory = nullptr;

void ISkillRuntimeFactory::RegisterFactory(
    RuntimeType type,
    std::shared_ptr<ISkillRuntimeFactory> factory) {
    
    if (!g_factory) {
        g_factory = std::make_shared<SkillRuntimeFactoryImpl>();
    }
    
    auto impl = std::dynamic_pointer_cast<SkillRuntimeFactoryImpl>(g_factory);
    if (impl) {
        impl->RegisterCreator(type, [factory]() {
            return factory->CreateRuntime(type);
        });
    }
}

SkillRuntimePtr ISkillRuntimeFactory::Create(RuntimeType type) {
    if (!g_factory) {
        // 延迟初始化
        g_factory = std::make_shared<SkillRuntimeFactoryImpl>();
        
        // 注册默认运行时
        RegisterFactory(RuntimeType::PYTHON, 
                       std::make_shared<PythonSkillRuntime>());
        RegisterFactory(RuntimeType::NODEJS,
                       std::make_shared<NodeSkillRuntime>());
    }
    
    return g_factory->CreateRuntime(type);
}

// ============================================================================
// 便捷函数
// ============================================================================

/**
 * @brief 创建 Python 运行时
 */
SkillRuntimePtr CreatePythonRuntime() {
    return ISkillRuntimeFactory::Create(RuntimeType::PYTHON);
}

/**
 * @brief 创建 Node.js 运行时
 */
SkillRuntimePtr CreateNodeRuntime() {
    return ISkillRuntimeFactory::Create(RuntimeType::NODEJS);
}

/**
 * @brief 根据技能描述符自动选择合适的运行时
 */
SkillRuntimePtr CreateRuntimeForSkill(const SkillDescriptor& descriptor) {
    const auto& runtime_name = descriptor.GetRuntime();
    
    if (runtime_name.find("python") != std::string::npos ||
        runtime_name.find("py") != std::string::npos) {
        return CreatePythonRuntime();
    }
    
    if (runtime_name.find("node") != std::string::npos ||
        runtime_name.find("javascript") != std::string::npos ||
        runtime_name.find("typescript") != std::string::npos) {
        return CreateNodeRuntime();
    }
    
    // 默认为 Python
    CS_LOG_INFO("SkillRuntimeFactory", 
               "Unknown runtime '" + runtime_name + "', using PYTHON");
    return CreatePythonRuntime();
}

} // namespace cs
