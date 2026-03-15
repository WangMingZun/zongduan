#pragma once
/**
 * @file SkillRuntimeFactory.h
 * @brief 技能运行时工厂 - 统一创建接口
 */

#include "ISkillRuntime.h"
#include "../SkillDescriptor.h"

namespace cs {

/**
 * @brief 创建 Python 运行时
 */
SkillRuntimePtr CreatePythonRuntime();

/**
 * @brief 创建 Node.js 运行时
 */
SkillRuntimePtr CreateNodeRuntime();

/**
 * @brief 为技能创建合适的运行时
 */
SkillRuntimePtr CreateRuntimeForSkill(const SkillDescriptor& descriptor);

} // namespace cs
