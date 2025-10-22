# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles/appvideoPro_autogen.dir/AutogenUsed.txt"
  "CMakeFiles/appvideoPro_autogen.dir/ParseCache.txt"
  "appvideoPro_autogen"
  )
endif()
