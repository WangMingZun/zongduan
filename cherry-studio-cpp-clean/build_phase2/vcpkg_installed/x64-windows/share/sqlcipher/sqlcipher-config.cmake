include(CMakeFindDependencyMacro)

find_dependency(OpenSSL)
if("dynamic" STREQUAL "static" AND NOT WIN32)
    find_dependency(Threads)
endif()

include(${CMAKE_CURRENT_LIST_DIR}/sqlcipher-targets.cmake)
