# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\PhotoNestV2_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\PhotoNestV2_autogen.dir\\ParseCache.txt"
  "PhotoNestV2_autogen"
  )
endif()
