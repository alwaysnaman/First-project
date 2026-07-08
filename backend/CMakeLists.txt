cmake_minimum_required(VERSION 3.10)
project(task_manager_backend)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(task_manager main.cpp)

target_include_directories(task_manager PRIVATE include)
target_link_libraries(task_manager PRIVATE Threads::Threads)

# cpp-httplib needs this on some platforms for HTTPS support (not used here,
# but left commented in case you extend the project):
# find_package(OpenSSL REQUIRED)
# target_link_libraries(task_manager PRIVATE OpenSSL::SSL OpenSSL::Crypto)
