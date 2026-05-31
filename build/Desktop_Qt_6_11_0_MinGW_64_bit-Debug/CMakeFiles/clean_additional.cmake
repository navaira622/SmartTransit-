# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\SmartTransit_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\SmartTransit_autogen.dir\\ParseCache.txt"
  "SmartTransit_autogen"
  )
endif()
