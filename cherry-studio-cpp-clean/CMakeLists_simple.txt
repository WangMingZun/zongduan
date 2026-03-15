cmake_minimum_required(VERSION 3.20)
project(CherryStudioLLMTest)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find packages
find_package(nlohmann_json CONFIG REQUIRED)

# LLM Provider sources only
set(LLM_SOURCES
    # Infrastructure - Logger only
    src/infrastructure/Logger.cpp
    
    # Services - HTTP
    src/services/http/HttpClient.cpp
    
    # Services - LLM Providers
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

# Test executable
add_executable(LLMProviderTest
    test_llm_providers_simple.cpp
    ${LLM_SOURCES}
)

# Link libraries
target_link_libraries(LLMProviderTest 
    nlohmann_json::nlohmann_json
)

# Compiler options for MSVC
if(MSVC)
  target_compile_options(LLMProviderTest PRIVATE
    /W3 /utf-8
  )
endif()

# Include directories
target_include_directories(LLMProviderTest PRIVATE
    src
)
