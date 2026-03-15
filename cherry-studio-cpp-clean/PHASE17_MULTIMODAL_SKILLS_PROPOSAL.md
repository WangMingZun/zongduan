================================================================================
Cherry Studio C++ Phase 17: 多模态与元技能库系统
VERSION 1.0 - 语音 + 视频 + 图文识别 + 能力适配 + 自创技能生态
================================================================================

【新增需求来源】用户明确要求：
1. 语音聊天、语音打电话、语音视频辅助
2. 各模型图文识别、工具调用能力
3. 为没有这些能力的模型提供转换对接
4. 有能力的模型不影响发挥，可调节
5. 能读懂各种格式的文档、视频
6. C++ 元技能库：AI 可以自己创建、对接、使用技能
7. 完整的前后端生态体系

【设计原则】
- 模块化设计，每模块独立编译验证
- 能力适配层：统一接口，透明转换
- 可插拔架构，不影响现有系统
- 完整的生态系统支持

================================================================================
Phase 17 子阶段划分
================================================================================

Phase 17-1: 语音交互系统 (Voice Interaction System)
──────────────────────────────────────────────────────────────────────────────
目标：实现完整的语音输入输出能力

17-1.1 Speech-to-Text (STT) Service
├── services/speech/SpeechService.h/.cpp
├── services/speech/ISTTProvider.h
├── services/speech/stt/WhisperSTTProvider.h/.cpp      # OpenAI Whisper
├── services/speech/stt/AzureSTTProvider.h/.cpp        # Azure Speech API
├── services/speech/stt/GoogleSTTProvider.h/.cpp       # Google Cloud STT
├── services/speech/stt/VoskSTTProvider.h/.cpp         # Vosk (离线开源)
└── infrastructure/VoiceInputHandler.h/.cpp            # 麦克风输入处理

17-1.2 Text-to-Speech (TTS) Service
├── services/speech/ITTSProvider.h
├── services/speech/tts/OpenAITTSProvider.h/.cpp       # OpenAI TTS
├── services/speech/tts/AzureTTSProvider.h/.cpp        # Azure Neural TTS
├── services/speech/tts/GoogleTTSProvider.h/.cpp       # Google Cloud TTS
├── services/speech/tts/EdgeTTSProvider.h/.cpp         # Edge TTS (免费)
└── services/speech/tts/PiperTTSProvider.h/.cpp        # Piper (离线开源)

17-1.3 Voice Chat Manager
├── modules/voicechat/VoiceChatManager.h/.cpp
├── modules/voicechat/VoiceCallSession.h/.cpp          # 语音通话会话
├── modules/voicechat/VoiceMessage.h/.cpp              # 语音消息
└── ui/controls/VoiceInputButton.h/.cpp                # 语音输入按钮

17-1.4 Audio Processing
├── services/audio/AudioService.h/.cpp
├── services/audio/AudioRecorder.h/.cpp                # 录音
├── services/audio/AudioPlayer.h/.cpp                  # 播放
├── services/audio/AudioConverter.h/.cpp               # 格式转换
├── services/audio/NoiseSuppression.h/.cpp             # 降噪
└── services/audio/VoiceActivityDetector.h/.cpp        # VAD 语音活动检测

依赖库 (vcpkg.json):
- whisper (OpenAI Whisper C++)
- vosk (离线 STT)
- piper-tts (离线 TTS)
- libsoundio (音频 IO)
- speexdsp (音频处理)
- webrtc-audio-processing (WebRTC 音频处理)

验证方式:
✅ 语音输入转文字测试
✅ 文字转语音输出测试
✅ 语音对话流程测试
✅ 离线模式测试


Phase 17-2: 多模态理解系统 (Multimodal Understanding)
──────────────────────────────────────────────────────────────────────────────
目标：让 AI 能理解图片、视频、文档内容

17-2.1 Image Understanding Service
├── services/multimodal/ImageUnderstandingService.h/.cpp
├── services/multimodal/IImageAnalyzer.h
├── services/multimodal/analyzers/CLIPImageAnalyzer.h/.cpp    # CLIP 图像理解
├── services/multimodal/analyzers/LLaVAAnalyzer.h/.cpp        # LLaVA 多模态
├── services/multimodal/analyzers/GeminiVisionAnalyzer.h/.cpp # Gemini Vision
└── services/multimodal/analyzers/QwenVLAnalyzer.h/.cpp       # Qwen-VL

17-2.2 Video Understanding Service
├── services/multimodal/VideoUnderstandingService.h/.cpp
├── services/multimodal/IVideoAnalyzer.h
├── services/multimodal/analyzers/VideoCLIPAnalyzer.h/.cpp    # Video-CLIP
├── services/multimodal/analyzers/InternVideoAnalyzer.h/.cpp  # InternVideo
└── services/multimodal/VideoFrameExtractor.h/.cpp            # 关键帧提取

17-2.3 Document Parser Service
├── services/document/DocumentParserService.h/.cpp
├── services/document/IParser.h
├── services/document/parsers/PDFParser.h/.cpp         # PDF 解析
├── services/document/parsers/WordParser.h/.cpp        # DOCX 解析
├── services/document/parsers/PowerPointParser.h/.cpp  # PPTX 解析
├── services/document/parsers/ExcelParser.h/.cpp       # XLSX 解析
├── services/document/parsers/MarkdownParser.h/.cpp    # MD 解析
├── services/document/parsers/HTMLParser.h/.cpp        # HTML 解析
├── services/document/parsers/TXTStructureParser.h/.cpp # TXT 结构分析
└── services/document/LayoutAnalyzer.h/.cpp            # 版面分析

17-2.4 Multimodal Fusion Engine
├── services/multimodal/MultimodalFusionEngine.h/.cpp
├── services/multimodal/FusionStrategy.h
├── services/multimodal/strategies/EarlyFusion.h/.cpp   # 早期融合
├── services/multimodal/strategies/LateFusion.h/.cpp    # 晚期融合
└── services/multimodal/strategies/HybridFusion.h/.cpp  # 混合融合

依赖库:
- opencv (计算机视觉)
- ffmpeg (视频处理)
- poppler (PDF 渲染)
- docx2txt (Word 解析)
- clip.cpp (CLIP 推理)
- llava.cpp (LLaVA 推理)

验证方式:
✅ 图片内容描述生成
✅ 视频关键内容提取
✅ 文档结构化解析
✅ 多模态联合推理


Phase 17-3: 能力适配转换层 (Capability Adapter Layer)
──────────────────────────────────────────────────────────────────────────────
目标：为没有某能力的模型提供透明转换，有能力的模型不受影响

17-3.1 Capability Detection System
├── services/capability/CapabilityDetector.h/.cpp
├── services/capability/ModelCapabilityProfile.h/.cpp
├── services/capability/CapabilityMatrix.h/.cpp        # 能力矩阵定义
└── services/capability/CapabilityRegistry.h/.cpp      # 能力注册中心

17-3.2 Model Capability Profiles
支持的能力维度：
├── CAP_TEXT_ONLY          = 仅文本
├── CAP_VISION             = 视觉理解
├── CAP_VOICE_IN           = 语音输入
├── CAP_VOICE_OUT          = 语音输出
├── CAP_VIDEO_UNDERSTAND   = 视频理解
├── CAP_DOCUMENT_PARSE     = 文档解析
├── CAP_TOOL_CALL          = 工具调用
├── CAP_MULTIMODAL_FUSION  = 多模态融合
└── CAP_SELF_LEARNING      = 自我学习

17-3.3 Transparent Adapter Pattern
├── services/adapter/CapabilityAdapter.h/.cpp
├── services/adapter/adapters/
│   ├── TextToSpeechAdapter.h/.cpp       # 文本→语音（为无 TTS 的模型）
│   ├── SpeechToTextAdapter.h/.cpp       # 语音→文本（为无 STT 的模型）
│   ├── ImageToTextAdapter.h/.cpp        # 图片→文本描述（为无 vision 的模型）
│   ├── VideoToTextAdapter.h/.cpp        # 视频→文本描述
│   └── DocumentToTextAdapter.h/.cpp     # 文档→结构化文本
└── services/adapter/AdapterChain.h/.cpp # 适配器链

17-3.4 Smart Routing System
├── services/router/ModelRouter.h/.cpp
├── services/router/RoutingStrategy.h
├── services/router/strategies/CapabilityBasedRouting.h/.cpp
├── services/router/strategies/PerformanceBasedRouting.h/.cpp
├── services/router/strategies/CostBasedRouting.h/.cpp
└── services/router/LoadBalancer.h/.cpp  # 负载均衡

17-3.5 Configuration Management
├── infrastructure/CapabilityConfig.h/.cpp
├── resources/capability_profiles.json   # 模型能力配置文件
└── resources/adapter_rules.json          # 适配规则配置

示例配置 (capability_profiles.json):
{
  "models": {
    "gpt-4-vision": {
      "capabilities": ["text", "vision", "tool_call"],
      "limits": {"max_image_size": "20MB", "max_images": 4}
    },
    "gpt-3.5-turbo": {
      "capabilities": ["text", "tool_call"],
      "adapters_needed": ["vision", "voice_in", "voice_out"]
    },
    "claude-3": {
      "capabilities": ["text", "vision", "tool_call"],
      "notes": "Native vision support"
    }
  },
  "adapters": {
    "vision": {
      "provider": "CLIP+LLaVA",
      "fallback": "GPT-4-Vision API"
    },
    "voice_in": {
      "provider": "Whisper",
      "offline_provider": "Vosk"
    },
    "voice_out": {
      "provider": "Azure Neural TTS",
      "free_provider": "Edge TTS"
    }
  }
}

验证方式:
✅ 自动检测模型能力
✅ 为无能力模型自动适配
✅ 有能力模型直连不受影响
✅ 适配器可配置切换


Phase 17-4: C++ 元技能库系统 (Meta-Skill Library)
──────────────────────────────────────────────────────────────────────────────
目标：AI 可以自己创建、对接、使用技能的完整生态系统

17-4.1 Skill Definition Framework
├── infrastructure/skills/ISkill.h                    # 技能接口
├── infrastructure/skills/SkillBase.h/.cpp            # 技能基类
├── infrastructure/skills/SkillDescriptor.h/.cpp      # 技能描述符
├── infrastructure/skills/SkillParameter.h/.cpp       # 技能参数
├── infrastructure/skills/SkillResult.h/.cpp          # 技能结果
└── infrastructure/skills/SkillCategory.h/.cpp        # 技能分类

技能描述符示例:
struct SkillDescriptor {
    std::string skill_id;           // 唯一标识
    std::string name;               // 技能名称
    std::string description;        // 技能描述
    std::string category;           // 分类
    std::string version;            // 版本号
    std::string author;             // 创建者 (AI/人类)
    std::vector<std::string> tags;  // 标签
    
    // 输入输出定义
    nlohmann::json input_schema;    // JSON Schema 定义输入
    nlohmann::json output_schema;   // JSON Schema 定义输出
    
    // 执行信息
    std::string entry_point;        // 入口函数/脚本路径
    std::string runtime;            // 运行时 (python/node/cpp/binary)
    std::map<std::string, std::string> env_vars; // 环境变量
    
    // 资源需求
    ResourceRequirements resources; // CPU/内存/GPU需求
    
    // 权限声明
    PermissionSet permissions;      // 需要的权限
};

17-4.2 Skill Runtime Environment
├── infrastructure/skills/SkillRuntime.h/.cpp         # 技能运行时
├── infrastructure/skills/runtimes/PythonSkillRuntime.h/.cpp
├── infrastructure/skills/runtimes/NodeSkillRuntime.h/.cpp
├── infrastructure/skills/runtimes/CppSkillRuntime.h/.cpp
├── infrastructure/skills/runtimes/BinarySkillRuntime.h/.cpp
└── infrastructure/skills/SandboxEnvironment.h/.cpp   # 沙箱环境

17-4.3 Skill Creation System (AI 自己创建技能)
├── modules/skills/SkillCreator.h/.cpp
├── modules/skills/SkillTemplate.h/.cpp               # 技能模板
├── modules/skills/templates/PythonSkillTemplate.h/.cpp
├── modules/skills/templates/APISkillTemplate.h/.cpp
├── modules/skills/templates/ToolSkillTemplate.h/.cpp
└── modules/skills/ScaffoldGenerator.h/.cpp           # 脚手架生成

AI 创建技能流程:
1. AI 分析需求 → 2. 选择技能模板 → 3. 填充代码 → 
4. 生成脚手架 → 5. 测试验证 → 6. 注册到技能库

17-4.4 Skill Registry & Discovery (技能注册与发现)
├── modules/skills/SkillRegistry.h/.cpp               # 技能注册中心
├── modules/skills/SkillDatabase.h/.cpp               # SQLite 存储
├── modules/skills/SkillSearch.h/.cpp                 # 技能搜索
├── modules/skills/SkillRecommendation.h/.cpp         # 技能推荐
└── resources/skill_catalog.json                      # 技能目录

17-4.5 Skill Composition System (技能组合)
├── modules/skills/SkillComposer.h/.cpp               # 技能编排
├── modules/skills/SkillWorkflow.h/.cpp               # 工作流
├── modules/skills/SkillPipeline.h/.cpp               # 流水线
├── modules/skills/SkillOrchestrator.h/.cpp           # 编排器
└── modules/skills/graph/SkillGraph.h/.cpp            # 技能图

技能组合示例:
// AI 可以组合多个技能完成复杂任务
SkillWorkflow workflow("ResearchAssistant");
workflow.addSkill(SearchWebSkill);
workflow.addSkill(DownloadPDFSkill);
workflow.addSkill(ExtractTextSkill);
workflow.addSkill(SummarizeSkill);
workflow.addSkill(TranslateSkill);
workflow.execute();

17-4.6 Skill Learning System (AI 自我学习)
├── modules/skills/SkillLearner.h/.cpp                # 技能学习器
├── modules/skills/learners/ImitationLearner.h/.cpp   # 模仿学习
├── modules/skills/learners/ReinforcementLearner.h/.cpp # 强化学习
├── modules/skills/learners/FewShotLearner.h/.cpp     # 少样本学习
└── modules/skills/SkillEvolution.h/.cpp              # 技能进化

学习机制:
- 从人类示范中学习技能
- 从成功/失败中优化技能
- 组合已有技能创造新技能
- 技能性能持续监控和优化

17-4.7 Skill Marketplace (技能市场)
├── modules/skills/SkillMarketplace.h/.cpp            # 技能市场
├── modules/skills/SkillSharing.h/.cpp                # 技能分享
├── modules/skills/SkillRating.h/.cpp                 # 评分系统
└── modules/skills/SkillVersioning.h/.cpp             # 版本管理

17-4.8 Pre-built Skills Library (预置技能库)
resources/skills/
├── builtin/                                          # 内置技能
│   ├── WebSearch/                                    # 联网搜索
│   │   ├── skill.json
│   │   ├── main.py
│   │   └── requirements.txt
│   ├── Calculator/                                   # 计算器
│   ├── Calendar/                                     # 日历管理
│   ├── Weather/                                      # 天气查询
│   ├── Translation/                                  # 翻译
│   ├── Summarization/                                # 摘要
│   ├── CodeExecution/                                # 代码执行
│   ├── FileManagement/                               # 文件管理
│   ├── DatabaseQuery/                                # 数据库查询
│   └── APIRequest/                                   # HTTP 请求
│
├── community/                                        # 社区技能
│   ├── GitHubHelper/                                 # GitHub 助手
│   ├── DataAnalysis/                                 # 数据分析
│   ├── ImageEditing/                                 # 图像编辑
│   └── ...
│
└── templates/                                        # 模板
    ├── python_skill_template/
    ├── node_skill_template/
    └── api_skill_template/

17-4.9 Skill Security & Sandboxing (安全与沙箱)
├── infrastructure/skills/SkillSecurity.h/.cpp        # 安全检查
├── infrastructure/skills/PermissionSystem.h/.cpp     # 权限系统
├── infrastructure/skills/SandboxIsolation.h/.cpp     # 沙箱隔离
├── infrastructure/skills/ResourceLimit.h/.cpp        # 资源限制
└── infrastructure/skills/AuditLogger.h/.cpp          # 审计日志

权限系统:
enum class Permission {
    NONE = 0,
    READ_FILE = 1 << 0,
    WRITE_FILE = 1 << 1,
    NETWORK_ACCESS = 1 << 2,
    EXECUTE_COMMAND = 1 << 3,
    ACCESS_DATABASE = 1 << 4,
    ACCESS_CAMERA = 1 << 5,
    ACCESS_MICROPHONE = 1 << 6,
    ACCESS_CLIPBOARD = 1 << 7,
    FULL_ACCESS = 0xFF
};

验证方式:
✅ AI 成功创建新技能
✅ AI 成功调用已有技能
✅ AI 成功组合多个技能
✅ 技能安全隔离有效
✅ 技能市场可分享


Phase 17-5: UI 集成与前端支持
──────────────────────────────────────────────────────────────────────────────

17-5.1 Voice UI Controls
├── ui/controls/VoiceWaveVisualizer.h/.cpp            # 声波可视化
├── ui/controls/VoiceInputPanel.h/.cpp                # 语音输入面板
├── ui/controls/VoiceSettingsDialog.h/.cpp            # 语音设置对话框
└── ui/views/VoiceChatView.h/.cpp                     # 语音聊天视图

17-5.2 Multimodal UI
├── ui/views/ImageAnalysisView.h/.cpp                 # 图像分析视图
├── ui/views/VideoAnalysisView.h/.cpp                 # 视频分析视图
├── ui/views/DocumentViewer.h/.cpp                    # 文档查看器
└── ui/dialogs/MultimodalInputDialog.h/.cpp           # 多模态输入对话框

17-5.3 Skill Management UI
├── ui/views/SkillManagerView.h/.cpp                  # 技能管理视图
├── ui/dialogs/CreateSkillDialog.h/.cpp               # 创建技能对话框
├── ui/dialogs/SkillSettingsDialog.h/.cpp             # 技能设置对话框
├── ui/widgets/SkillCard.h/.cpp                       # 技能卡片
└── ui/widgets/SkillGraphWidget.h/.cpp                # 技能图编辑器

17-5.4 Settings & Configuration UI
├── ui/dialogs/CapabilitySettingsDialog.h/.cpp        # 能力设置
├── ui/dialogs/AdapterConfigDialog.h/.cpp             # 适配器配置
└── ui/dialogs/ModelProfileDialog.h/.cpp              # 模型配置


Phase 17-6: 后端服务与 API
──────────────────────────────────────────────────────────────────────────────

17-6.1 REST API Extensions
├── services/api/SkillAPI.h/.cpp                      # 技能 API
├── services/api/VoiceAPI.h/.cpp                      # 语音 API
├── services/api/MultimodalAPI.h/.cpp                 # 多模态 API
└── resources/api_specifications/
    ├── skills_api.yaml
    ├── voice_api.yaml
    └── multimodal_api.yaml

17-6.2 WebSocket Real-time Communication
├── services/websocket/VoiceStreamHandler.h/.cpp      # 语音流处理
├── services/websocket/MultimodalStreamHandler.h/.cpp # 多模态流处理
└── services/websocket/SkillEventHandler.h/.cpp       # 技能事件处理

17-6.3 Microservices Architecture (可选扩展)
├── services/microservices/SkillExecutionService.h/.cpp
├── services/microservices/VoiceProcessingService.h/.cpp
└── services/microservices/MultimodalAnalysisService.h/.cpp


Phase 17-7: 测试与验证
──────────────────────────────────────────────────────────────────────────────

17-7.1 Unit Tests
├── test_voice_stt_tts.cpp                            # 语音测试
├── test_multimodal_understanding.cpp                 # 多模态测试
├── test_capability_adapter.cpp                       # 能力适配测试
├── test_skill_creation.cpp                           # 技能创建测试
├── test_skill_execution.cpp                          # 技能执行测试
└── test_skill_composition.cpp                        # 技能组合测试

17-7.2 Integration Tests
├── test_voice_chat_integration.cpp                   # 语音聊天集成
├── test_multimodal_qa.cpp                            # 多模态问答
├── test_ai_created_skill_usage.cpp                   # AI 自创技能使用
└── test_full_workflow.cpp                            # 完整工作流

17-7.3 Performance Benchmarks
├── benchmark_voice_latency.cpp                       # 语音延迟测试
├── benchmark_multimodal_throughput.cpp               # 多模态吞吐量
├── benchmark_skill_execution_time.cpp                # 技能执行时间
└── benchmark_adapter_overhead.cpp                    # 适配器开销


Phase 17-8: 文档与生态
──────────────────────────────────────────────────────────────────────────────

17-8.1 Developer Documentation
├── docs/SKILL_DEVELOPMENT_GUIDE.md                   # 技能开发指南
├── docs/ADAPTER_DEVELOPMENT_GUIDE.md                 # 适配器开发指南
├── docs/API_REFERENCE.md                             # API 参考
└── docs/ARCHITECTURE_OVERVIEW.md                     # 架构总览

17-8.2 User Documentation
├── docs/VOICE_CHAT_GUIDE.md                          # 语音聊天指南
├── docs/MULTIMODAL_FEATURES_GUIDE.md                 # 多模态功能指南
├── docs/SKILL_MARKETPLACE_GUIDE.md                   # 技能市场指南
└── docs/FAQ.md                                       # 常见问题

17-8.3 Sample Projects
├── examples/skills/custom_skill_example/             # 自定义技能示例
├── examples/workflows/research_workflow/             # 研究工作流示例
└── examples/adapters/vision_adapter/                 # 视觉适配器示例


================================================================================
技术栈总结
================================================================================

【新增依赖库】
vcpkg.json 添加:
- whisper (STT)
- vosk (离线 STT)
- piper-tts (TTS)
- edge-tts (免费 TTS)
- opencv (计算机视觉)
- ffmpeg (视频处理)
- poppler (PDF 渲染)
- clip.cpp (CLIP)
- llava.cpp (LLaVA)
- libsoundio (音频 IO)
- speexdsp (音频处理)

【核心设计理念】
1. 能力适配层：透明转换，有无能力都可用
2. 元技能库：AI 自主创造、组合、进化技能
3. 模块化：每个组件独立可测试
4. 可扩展：插件式架构，易于添加新能力
5. 安全性：沙箱隔离，权限控制
6. 生态完整：前端 UI + 后端 API + 开发者工具 + 用户文档

【预期成果】
✅ 完整的语音交互能力（聊天、电话会议）
✅ 强大的多模态理解（图文、视频、文档）
✅ 智能的能力适配（自动检测、透明转换）
✅ 自进化的技能生态（AI 自创自用自优化）
✅ 前后端完整支持（UI+API+ 文档）
✅ 100% 兼容现有系统（无侵入式升级）

【开发顺序】
严格按照 Phase 17-1 → 17-8 顺序实施
每个子 Phase 可独立编译验证
预计总代码量：约 500-800 KB

================================================================================
下一步行动
================================================================================

等待用户确认此设计方案后，开始按 Phase 实施。
建议从 Phase 17-4（元技能库）开始，因为它是核心基础设施。
