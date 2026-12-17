add_executable(sms
    src/main.cpp
    src/student.cpp
    src/manager.cpp
    src/storage.cpp
)
target_include_directories(sms PRIVATE include)
