#----------------------------------------------------------------
# Generated CMake target import file for configuration "Debug".
#----------------------------------------------------------------

# Commands may need to know the format version.
set(CMAKE_IMPORT_FILE_VERSION 1)

# Import target "sqlcipher::sqlcipher" for configuration "Debug"
set_property(TARGET sqlcipher::sqlcipher APPEND PROPERTY IMPORTED_CONFIGURATIONS DEBUG)
set_target_properties(sqlcipher::sqlcipher PROPERTIES
  IMPORTED_IMPLIB_DEBUG "${_IMPORT_PREFIX}/debug/lib/sqlcipher.lib"
  IMPORTED_LOCATION_DEBUG "${_IMPORT_PREFIX}/debug/bin/sqlcipher.dll"
  )

list(APPEND _cmake_import_check_targets sqlcipher::sqlcipher )
list(APPEND _cmake_import_check_files_for_sqlcipher::sqlcipher "${_IMPORT_PREFIX}/debug/lib/sqlcipher.lib" "${_IMPORT_PREFIX}/debug/bin/sqlcipher.dll" )

# Commands beyond this point should not need to know the version.
set(CMAKE_IMPORT_FILE_VERSION)
