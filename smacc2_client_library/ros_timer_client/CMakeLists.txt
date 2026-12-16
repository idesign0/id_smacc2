cmake_minimum_required(VERSION 3.5)
project(ros_timer_client)

# Default to C++17
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 17)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(smacc2 REQUIRED)
find_package(Boost COMPONENTS thread REQUIRED)

include_directories(
  ${PROJECT_NAME}
  include
  ${smacc2_INCLUDE_DIRS}
)

add_library(${PROJECT_NAME}
  src/${PROJECT_NAME}/timer_client.cpp
  src/${PROJECT_NAME}/cb_timer.cpp
  src/${PROJECT_NAME}/cb_timer_countdown_loop.cpp
  src/${PROJECT_NAME}/cb_timer_countdown_once.cpp
)
# ${smacc2_LIBRARIES} rather than the bare name: smacc2 exports through
# ament_cmake_export_libraries, which resolves it to an absolute path, while "smacc2" alone
# reaches the linker as -lsmacc2 and is only found where the install lib directory happens to
# be searched ("ld: library 'smacc2' not found").
target_link_libraries(${PROJECT_NAME} ${Boost_LIBRARIES} ${smacc2_LIBRARIES})
target_include_directories(${PROJECT_NAME} PUBLIC ${smacc2_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} ${smacc2_LIBRARIES})

ament_export_include_directories(include)
ament_export_dependencies(smacc2 Boost)
ament_export_libraries(${PROJECT_NAME} ${Boost_LIBRARIES})

install(
  DIRECTORY include/
  DESTINATION include
)

install(TARGETS
  ${PROJECT_NAME}
  DESTINATION lib/)

ament_package()
