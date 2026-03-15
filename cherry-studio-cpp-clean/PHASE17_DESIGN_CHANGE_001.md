================================================================================
Phase 17 设计变更通知
编号：DCN-17-001
主题：技能质量策略调整为"全巧手模式"
================================================================================

【用户需求变更】
原需求：技能分巧拙三档 (Premium/Standard/Economy)
新需求：私人使用，只要巧手 (Premium Only)

【变更原因】
✅ 个人使用场景：质量优先于成本
✅ 用户体验第一：不需要廉价替代方案
✅ 简化系统设计：减少路由复杂度
✅ 资源充分利用：本地高性能硬件可承载

【影响范围】
- Phase 17-4: 元技能库 - 移除质量分级配置
- Phase 17-3: 能力适配层 - 只保留最佳适配器
- Phase 17-1/2: 语音/多模态 - 全部使用顶级方案


================================================================================
新设计方案：全巧手模式 (All-Premium Strategy)
================================================================================

──────────────────────────────────────────────────────────────────────────────
一、技能配置简化
──────────────────────────────────────────────────────────────────────────────

原设计（已废弃）:
```json
{
  "skills": {
    "image_analysis": {
      "tiers": {
        "premium": {...},
        "standard": {...},
        "economy": {...}
      }
    }
  }
}
```

新设计（简化版）:
```json
{
  "skills": {
    "image_analysis": {
      "mode": "PREMIUM_ONLY",
      "adapters": [
        {
          "provider": "GPT-4-Vision",
          "priority": 1,
          "fallback": "LLaVA-1.6-34B"
        },
        {
          "provider": "LLaVA-1.6-34B",
          "priority": 2,
          "fallback": "Qwen-VL-Max"
        }
      ],
      "quality_thresholds": {
        "min_accuracy": 0.95,
        "max_latency_ms": 1000,
        "require_confidence": true
      }
    }
  }
}
```

核心变化:
✅ 移除 tier 分级配置
✅ 直接指定最佳适配器列表
✅ 设置严格的质量阈值
✅ 只有主备切换，没有降级


──────────────────────────────────────────────────────────────────────────────
二、智能路由简化
──────────────────────────────────────────────────────────────────────────────

原设计（复杂路由）:
```cpp
// 需要根据质量/速度/成本计算最优解
auto adapter = router.SelectBalanced(req, constraint);
```

新设计（简单直连）:
```cpp
class PremiumOnlyRouter {
public:
    std::unique_ptr<Adapter> SelectBest(
        const std::string& skill_id,
        const SkillInput& input) {
        
        // 1. 获取该技能的顶级适配器列表
        const auto& config = SkillConfig::Get(skill_id);
        
        // 2. 按优先级尝试
        for (const auto& adapter_config : config.adapters) {
            try {
                auto adapter = AdapterFactory::Create(adapter_config.provider);
                
                // 3. 验证是否满足质量阈值
                if (adapter->GetAccuracy() >= config.quality_thresholds.min_accuracy) {
                    return adapter;  // ✅ 找到最佳
                }
            }
            catch (const std::exception& e) {
                CS_LOG_WARN("PremiumRouter", 
                    adapter_config.provider + " failed: " + e.what());
                // 继续尝试下一个
            }
        }
        
        // 所有顶级方案都失败
        throw SkillExecutionException("所有高质量方案均不可用");
    }
};
```

特点:
✅ 不计算平衡得分
✅ 只用最好的
✅ 不行就换第二好的
✅ 绝不降级到"够用就行"


──────────────────────────────────────────────────────────────────────────────
三、预置技能清单（全巧手版）
──────────────────────────────────────────────────────────────────────────────

resources/skills/premium_catalog.json
{
  "vision_skills": {
    "image_understanding": {
      "primary": "GPT-4-Vision",           // 最强视觉
      "backup": "LLaVA-1.6-34B",          // 开源最强
      "offline": "Qwen-VL-Max",           // 离线最强
      "requirements": {
        "min_accuracy": 0.95,
        "support_languages": ["zh", "en"],
        "support_multi_image": true
      }
    },
    
    "ocr_advanced": {
      "primary": "Azure Computer Vision OCR",  // 业界最强 OCR
      "backup": "PaddleOCR v4",               // 中文优化
      "offline": "Tesseract 5 + LSTM",        // 离线方案
      "requirements": {
        "min_accuracy": 0.98,
        "support_handwriting": true,
        "support_form_layout": true
      }
    },
    
    "chart_analysis": {
      "primary": "Plotly Chart Understanding + GPT-4V",
      "backup": "LLaVA-Chart",
      "requirements": {
        "chart_types": ["line", "bar", "pie", "scatter", "heatmap", "radar"],
        "min_accuracy": 0.96
      }
    }
  },
  
  "voice_skills": {
    "speech_to_text": {
      "primary": "Whisper Large-v3",        // 多语言最强
      "backup": "Azure Speech API",         // 商业最强
      "offline": "Vosk Large",              // 离线可用
      "requirements": {
        "wer_max": 0.05,                    // 词错误率 < 5%
        "support_realtime": true,
        "support_speaker_diarization": true
      }
    },
    
    "text_to_speech": {
      "primary": "Azure Neural TTS",        // 最自然
      "backup": "Edge TTS (High Quality)",  // 免费且好
      "offline": "Piper HQ",                // 离线高质量
      "requirements": {
        "mos_score_min": 4.5,               // 平均意见得分
        "support_emotion": true,
        "support_prosody_control": true
      }
    }
  },
  
  "document_skills": {
    "pdf_parser": {
      "primary": "Adobe PDF Services API",  // 官方解析
      "backup": "Poppler + Layout Analysis",
      "requirements": {
        "preserve_layout": true,
        "extract_tables": true,
        "extract_figures": true,
        "support_scanned_pdf": true  // OCR 支持
      }
    },
    
    "word_parser": {
      "primary": "Microsoft Graph API",     // 原生解析
      "backup": "docx2txt Enhanced",
      "requirements": {
        "preserve_formatting": true,
        "extract_comments": true,
        "extract_tracked_changes": true
      }
    }
  },
  
  "analysis_skills": {
    "deep_research": {
      "primary": "Perplexity Pro + GPT-4",  // 联网搜索 + 深度分析
      "backup": "Consensus AI",
      "requirements": {
        "source_count_min": 10,             // 至少引用 10 个来源
        "fact_checking": true,
        "citation_format": "APA"
      }
    },
    
    "data_analysis": {
      "primary": "Code Interpreter + Python", // 代码执行分析
      "backup": "Wolfram Alpha Pro",
      "requirements": {
        "statistical_tests": true,
        "visualization": true,
        "export_formats": ["csv", "xlsx", "png"]
      }
    }
  },
  
  "creation_skills": {
    "content_writing": {
      "primary": "Claude-3-Opus",           // 长文最强
      "backup": "GPT-4-Turbo",
      "requirements": {
        "max_tokens": 128000,
        "coherence_score_min": 0.9,
        "style_adaptation": true
      }
    },
    
    "code_generation": {
      "primary": "Claude-3.5-Sonnet",       // 编程最强
      "backup": "GPT-4-Turbo + Copilot",
      "requirements": {
        "languages": ["python", "cpp", "js", "java", "go"],
        "unit_test_generation": true,
        "security_review": true
      }
    },
    
    "image_creation": {
      "primary": "DALL-E 3",                // 理解力最强
      "backup": "Midjourney v6",            // 艺术性最强
      "backup2": "Stable Diffusion XL",     // 可控性最强
      "requirements": {
        "resolution_min": "1024x1024",
        "prompt_adherence_min": 0.9,
        "support_inpainting": true
      }
    }
  }
}


──────────────────────────────────────────────────────────────────────────────
四、性能保障措施
──────────────────────────────────────────────────────────────────────────────

1. 并发优化
```cpp
class ParallelSkillExecutor {
public:
    // 对于关键任务，同时调用多个顶级模型，取最佳结果
    SkillResult ExecuteParallel(
        const std::vector<std::string>& providers,
        const SkillInput& input) {
        
        // 同时调用 GPT-4V + LLaVA + Qwen-VL
        auto futures = ExecuteAllAsync(providers, input);
        
        // 等待所有结果
        std::vector<SkillResult> results;
        for (auto& future : futures) {
            results.push_back(future.get());
        }
        
        // 投票选择最佳
        return SelectByConsensus(results);
    }
};
```

2. 缓存优化
```cpp
class PremiumCache {
    // 昂贵的顶级结果必须缓存
    void CacheResult(const SkillInput& input, 
                     const SkillResult& result,
                     Duration ttl = 24h) {
        
        // 使用高质量向量相似度检索
        auto embedding = EmbeddingModel::Encode(input);
        cache_.Store(embedding, result, ttl);
    }
    
    // 相似查询直接返回缓存，避免重复调用 API
    std::optional<SkillResult> FindSimilar(
        const SkillInput& query,
        double similarity_threshold = 0.95) {
        
        return cache_.Retrieve(query.embedding, similarity_threshold);
    }
};
```

3. 预加载优化
```cpp
class SkillPreloader {
    // 预测用户可能需要什么技能，提前加载
    void PredictAndPreload(const UserContext& context) {
        if (context.time == "morning") {
            PreloadSkill("news_summary");
        }
        if (context.current_task == "meeting") {
            PreloadSkill("voice_transcription");
            PreloadSkill("meeting_minutes");
        }
        if (context.uploaded_file.type == "pdf") {
            PreloadSkill("pdf_analysis");
        }
    }
};
```


──────────────────────────────────────────────────────────────────────────────
五、质量保证体系
──────────────────────────────────────────────────────────────────────────────

1. 实时监控
```cpp
class QualityMonitor {
    void OnSkillExecuted(const SkillResult& result) {
        // 检查是否达到巧手标准
        if (result.accuracy < 0.95) {
            CS_LOG_ERROR("QualityAlert", 
                "技能精度不足：" + result.skill_id);
            
            // 自动触发改进流程
            ImprovementEngine::AnalyzeAndOptimize(result.skill_id);
        }
        
        if (result.latency_ms > 1000) {
            CS_LOG_WARN("PerformanceAlert", 
                "延迟过高：" + result.latency_ms + "ms");
        }
    }
};
```

2. 用户反馈闭环
```cpp
class FeedbackLoop {
    void CollectUserRating(const SkillExecution& exec, 
                           int stars) {  // 1-5 星
        if (stars < 4) {  // 低于 4 星就要改进
            ImprovementTicket ticket;
            ticket.skill_id = exec.skill_id;
            ticket.issue = "用户评分低";
            ticket.details = user_comments;
            
            ImprovementQueue::Push(ticket);
        }
    }
};
```

3. 持续进化
```cpp
class ContinuousImprovement {
    void WeeklyReview() {
        // 每周 review 所有技能表现
        for (auto& skill : all_skills_) {
            auto stats = GetWeeklyStats(skill.id);
            
            if (stats.avg_accuracy < 0.95 ||
                stats.avg_user_rating < 4.0) {
                
                // 找出更好的替代方案
                auto better = FindBetterAlternative(skill.id);
                if (better) {
                    ReplaceProvider(skill.id, better);
                    CS_LOG_INFO("Upgrade", 
                        skill.id + " 已升级到更优方案");
                }
            }
        }
    }
};
```


──────────────────────────────────────────────────────────────────────────────
六、成本控制（虽然是私人用，但也要合理）
──────────────────────────────────────────────────────────────────────────────

1. 智能配额管理
```json
{
  "quota_management": {
    "daily_budget": {
      "openai_api": "$10/day",      // 每天 10 美元预算
      "anthropic_api": "$8/day",
      "azure_api": "$5/day"
    },
    
    "usage_tracking": {
      "enable_alerts": true,
      "alert_threshold": 0.8,       // 用到 80% 就提醒
      "auto_throttle": false        // 私人用不自动限流
    }
  }
}
```

2. 成本优化建议
```cpp
class CostOptimizer {
    // 在保证质量前提下，选择性价比更高的方案
    void SuggestOptimization(const std::string& skill_id) {
        auto current = GetCurrentProvider(skill_id);
        auto alternatives = FindAlternatives(skill_id);
        
        for (const auto& alt : alternatives) {
            if (alt.quality >= current.quality * 0.98 &&  // 质量相当
                alt.cost <= current.cost * 0.7) {         // 便宜 30%+
                
                CS_LOG_INFO("CostSaver", 
                    "发现更优方案：" + alt.name);
                NotifyUser(alt);  // 提醒用户是否切换
            }
        }
    }
};
```


================================================================================
实施影响评估
================================================================================

【正面影响】
✅ 用户体验极佳：每次都是最佳质量
✅ 系统简化：无需复杂的路由算法
✅ 开发效率提升：少写很多配置代码
✅ 维护成本降低：只需维护顶级方案

【需要注意】
⚠️ API 成本上升：需要合理管理配额
⚠️ 离线场景：必须准备离线备用方案
⚠️ 隐私考虑：敏感数据尽量本地处理


================================================================================
下一步行动
================================================================================

立即开始实施 Phase 17-4.1（元技能库核心框架），采用"全巧手模式"：

1. 创建 infrastructure/skills/ 目录结构
2. 实现 ISkill.h（技能接口）
3. 实现 SkillBase.h/.cpp（技能基类）
4. 实现 SkillDescriptor.h/.cpp（技能描述符）
5. 配置顶级适配器清单
6. 编写单元测试
7. 编译验证

每个环节都按最高质量标准执行！

请批准开始实施！🎯
