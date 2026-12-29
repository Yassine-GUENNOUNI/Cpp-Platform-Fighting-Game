cmake_minimum_required(VERSION 3.4)
set(CMAKE_OSX_ARCHITECTURES x86_64) #Apple Silicon
project(ProjetAPRO)
list(APPEND CMAKE_FRAMEWORK_PATH /Library/Frameworks) #Mac, why not auto?

find_package(Imagine REQUIRED COMPONENTS Images)

add_executable(ProjetAPRO
    main.cpp
    vector.h
    vector.cpp
    character.h
    stage.h
    attack.h
    character.cpp
    stage.cpp
    attack.cpp)
target_link_libraries(ProjetAPRO Imagine::Images)
