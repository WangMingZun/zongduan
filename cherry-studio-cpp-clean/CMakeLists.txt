cmake_minimum_required(VERSION 3.26)
project(CherryStudioCpp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# Windows SDK 版本检查
if(WIN32)
    add_definitions(-D_WIN32_WINNT=0x0A00)  # Windows 10 1903+
    add_definitions(-DWINVER=0x0A00)
endif()

# Find packages
# Set vcpkg installation path if not using toolchain
if(DEFINED ENV{VCPKG_ROOT})
    list(APPEND CMAKE_PREFIX_PATH "$ENV{VCPKG_ROOT}/installed/x64-windows")
endif()

find_package(unofficial-sqlite3 CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(Tesseract CONFIG REQUIRED)
find_package(Leptonica CONFIG REQUIRED)
find_package(AWSSDK REQUIRED COMPONENTS core s3)

# 编译器选项（强制规范 §9）
if(MSVC)
    add_compile_options(
        /W4          # 警告级别 4
        /WX          # 警告视为错误
        /permissive- # 严格遵循标准
        /sdl         # 安全检查
        /guard:cf    # 控制流保护
        /GS          # 缓冲区安全检查
        /utf-8       # UTF-8 编码
        /Zc:__cplusplus
        /bigobj      # 支持大对象文件
    )
    
    # Release 优化选项
    add_compile_options($<$<CONFIG:Release>:/O2>)
    add_compile_options($<$<CONFIG:Release>:/GL>)
    add_link_options($<$<CONFIG:Release>:/LTCG>)
endif()

# 预处理器定义
add_compile_definitions(
    UNICODE
    _UNICODE
    WIN32_LEAN_AND_MEAN
    NOMINMAX
    _CRT_SECURE_NO_WARNINGS
    WINHTTP_OPTION_DISABLE_FEATURE_CERT_REVOCATION_CHECK
)

# 包含目录
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/infrastructure
    ${CMAKE_CURRENT_SOURCE_DIR}/src/services
    ${CMAKE_CURRENT_SOURCE_DIR}/src/modules
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ui
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ui/controls
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ui/views
    ${CMAKE_CURRENT_SOURCE_DIR}/src/ui/dialogs
)

# 源文件分组收集
set(INFRASTRUCTURE_SOURCES
    src/infrastructure/Logger.cpp
    src/infrastructure/CrashHandler.cpp
    src/infrastructure/Database.cpp
    src/infrastructure/EventBus.cpp
    src/infrastructure/I18n.cpp
    src/infrastructure/ThreadPool.cpp
    src/infrastructure/Utils.cpp
    src/infrastructure/Config.cpp
    src/infrastructure/VectorStore.cpp
    src/infrastructure/AutoUpdater.cpp
)

set(SERVICES_HTTP_SOURCES
    src/services/http/HttpClient.cpp
)

set(SERVICES_CRYPTO_SOURCES
    src/services/crypto/CryptoService.cpp
)

set(SERVICES_LLM_SOURCES
    src/services/llm/LLMService.cpp
    src/services/llm/LLMProviderFactory.cpp
    src/services/llm/OpenAIProvider.cpp
    src/services/llm/AnthropicProvider.cpp
    src/services/llm/GeminiProvider.cpp
    src/services/llm/AzureProvider.cpp
    src/services/llm/DeepSeekProvider.cpp
    src/services/llm/QwenProvider.cpp
    src/services/llm/ZhipuProvider.cpp
    src/services/llm/MoonshotProvider.cpp
    src/services/llm/BaiduProvider.cpp
    src/services/llm/GroqProvider.cpp
    src/services/llm/MistralProvider.cpp
    src/services/llm/FireworksProvider.cpp
    src/services/llm/SiliconFlowProvider.cpp
    src/services/llm/TogetherProvider.cpp
    src/services/llm/PerplexityProvider.cpp
    src/services/llm/CustomProvider.cpp
)

# 新模块源文件
set(MODULES_FILEMGR_SOURCES
    src/modules/filemgr/FileType.cpp
)

set(MODULES_CLI_SOURCES
    src/modules/cli/CLIRuleEngine.cpp
)

set(MODULES_REASONING_SOURCES
    src/modules/reasoning/ReasoningEnhancer.cpp
)

set(MAIN_SOURCES
    src/main.cpp
    src/Application.cpp
)

# 所有源文件
set(ALL_SOURCES
    ${MAIN_SOURCES}
    ${INFRASTRUCTURE_SOURCES}
    ${SERVICES_HTTP_SOURCES}
    ${SERVICES_CRYPTO_SOURCES}
    ${SERVICES_LLM_SOURCES}
    ${MODULES_FILEMGR_SOURCES}
    ${MODULES_CLI_SOURCES}
    ${MODULES_REASONING_SOURCES}
)

# 添加可执行文件
add_executable(CherryStudioCpp WIN32 ${ALL_SOURCES})

# 查找并链接库
find_package(unofficial-sodium CONFIG REQUIRED)

# 链接库
target_link_libraries(CherryStudioCpp PRIVATE
    # Windows 原生库
    winhttp
    wininet
    bcrypt
    windowsapp
    runtimeobject
    comctl32
    shlwapi
    shell32
    dwmapi
    ole32
    uuid
    
    # vcpkg 库
    unofficial::sqlite3::sqlite3
    nlohmann_json::nlohmann_json
    Tesseract::libtesseract
    leptonica
    aws-cpp-sdk-core
    aws-cpp-sdk-s3
    
    # libsodium (via find_package)
    unofficial-sodium::sodium
    
    # 线程库
    Threads::Threads
)

# 输出目录
set_target_properties(CherryStudioCpp PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_BINARY_DIR}/bin/Debug"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_BINARY_DIR}/bin/Release"
    RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO "${CMAKE_BINARY_DIR}/bin/RelWithDebInfo"
)

# 资源文件（如果有）- Phase 1 暂时禁用
# if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/resources/resources.rc")
#     target_sources(CherryStudioCpp PRIVATE resources/resources.rc)
# endif()

# 测试目标（可选）
option(BUILD_TESTING "Build tests" ON)
if(BUILD_TESTING)
    find_package(GTest CONFIG REQUIRED)
    enable_testing()
    
    # Phase 2: HTTP + Crypto Service Tests
    add_executable(CherryStudioCpp_Phase2_Tests test_phase2.cpp ${ALL_SOURCES})
    target_link_libraries(CherryStudioCpp_Phase2_Tests PRIVATE
        GTest::gtest_main
        winhttp wininet bcrypt windowsapp runtimeobject comctl32 shlwapi shell32 dwmapi ole32 uuid
        unofficial::sqlite3::sqlite3
        nlohmann_json::nlohmann_json
        Tesseract::libtesseract
        leptonica
        aws-cpp-sdk-core
        aws-cpp-sdk-s3
        Threads::Threads
    )
    set_target_properties(CherryStudioCpp_Phase2_Tests PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/tests"
    )
    
    # Phase 3: LLM Service Tests
    add_executable(CherryStudioCpp_Phase3_Tests test_phase3.cpp ${ALL_SOURCES})
    target_link_libraries(CherryStudioCpp_Phase3_Tests PRIVATE
        winhttp wininet bcrypt windowsapp runtimeobject comctl32 shlwapi shell32 dwmapi ole32 uuid
        unofficial::sqlite3::sqlite3
        nlohmann_json::nlohmann_json
        Tesseract::libtesseract
        leptonica
        aws-cpp-sdk-core
        aws-cpp-sdk-s3
        Threads::Threads
    )
    set_target_properties(CherryStudioCpp_Phase3_Tests PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/tests"
    )
    
    # CryptoService V2 Tests (Optimized)
    add_executable(CryptoServiceV2_Tests test_crypto_v2.cpp ${ALL_SOURCES})
    target_sources(CryptoServiceV2_Tests PRIVATE
        src/services/crypto/CryptoServiceV2.cpp
    )
    target_link_libraries(CryptoServiceV2_Tests PRIVATE
        winhttp wininet bcrypt windowsapp runtimeobject comctl32 shlwapi shell32 dwmapi ole32 uuid
        unofficial::sqlite3::sqlite3
        nlohmann_json::nlohmann_json
        Tesseract::libtesseract
        leptonica
        aws-cpp-sdk-core
        aws-cpp-sdk-s3
        
        # libsodium (via find_package)
        unofficial-sodium::sodium
        
        Threads::Threads
    )
    set_target_properties(CryptoServiceV2_Tests PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/tests"
    )
    
    # Phase 17-4.1: Skill Basic Tests
    add_executable(CherryStudioCpp_Phase17_SkillTests test_skill_basic.cpp ${ALL_SOURCES})
    target_link_libraries(CherryStudioCpp_Phase17_SkillTests PRIVATE
        winhttp wininet bcrypt windowsapp runtimeobject comctl32 shlwapi shell32 dwmapi ole32 uuid
        unofficial::sqlite3::sqlite3
        nlohmann_json::nlohmann_json
        Tesseract::libtesseract
        leptonica
        aws-cpp-sdk-core
        aws-cpp-sdk-s3
        unofficial-sodium::sodium
        Threads::Threads
    )
    set_target_properties(CherryStudioCpp_Phase17_SkillTests PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/tests"
    )
    
    # Phase 17-4.2: Runtime Integration Tests
    add_executable(CherryStudioCpp_Phase17_RuntimeTests test_runtime_integration.cpp ${ALL_SOURCES})
    target_link_libraries(CherryStudioCpp_Phase17_RuntimeTests PRIVATE
        winhttp wininet bcrypt windowsapp runtimeobject comctl32 shlwapi shell32 dwmapi ole32 uuid
        unofficial::sqlite3::sqlite3
        nlohmann_json::nlohmann_json
        Tesseract::libtesseract
        leptonica
        aws-cpp-sdk-core
        aws-cpp-sdk-s3
        unofficial-sodium::sodium
        Threads::Threads
    )
    set_target_properties(CherryStudioCpp_Phase17_RuntimeTests PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/tests"
    )
    
    # Phase 17-4.3: Skill Registry Tests
    add_executable(CherryStudioCpp_Phase17_RegistryTests test_registry.cpp ${ALL_SOURCES})
    target_link_libraries(CherryStudioCpp_Phase17_RegistryTests PRIVATE
        winhttp wininet bcrypt windowsapp runtimeobject comctl32 shlwapi shell32 dwmapi ole32 uuid
        unofficial::sqlite3::sqlite3
        nlohmann_json::nlohmann_json
        Tesseract::libtesseract
        leptonica
        aws-cpp-sdk-core
        aws-cpp-sdk-s3
        unofficial-sodium::sodium
        Threads::Threads
    )
    set_target_properties(CherryStudioCpp_Phase17_RegistryTests PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/tests"
    )
    
    # Phase 17-4.4: Skill Builder Tests
    add_executable(CherryStudioCpp_Phase17_BuilderTests test_skill_builder.cpp ${ALL_SOURCES})
    target_link_libraries(CherryStudioCpp_Phase17_BuilderTests PRIVATE
        winhttp wininet bcrypt windowsapp runtimeobject comctl32 shlwapi shell32 dwmapi ole32 uuid
        unofficial::sqlite3::sqlite3
        nlohmann_json::nlohmann_json
        Tesseract::libtesseract
        leptonica
        aws-cpp-sdk-core
        aws-cpp-sdk-s3
        unofficial-sodium::sodium
        Threads::Threads
    )
    set_target_properties(CherryStudioCpp_Phase17_BuilderTests PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/tests"
    )
endif()
