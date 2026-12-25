cmake_minimum_required(VERSION 3.24)          
project(SeulContreTous LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Test)   
qt_standard_project_setup()                                


option(SCT_WARNINGS_AS_ERRORS "Fail the build on any warning" OFF)
set(CMAKE_COMPILE_WARNING_AS_ERROR ${SCT_WARNINGS_AS_ERRORS})
if(MSVC)
  add_compile_options(/W4)
else()
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()


qt_add_library(gamelogic STATIC
  game.cpp game.hpp
  player.cpp player.hpp
  gun.cpp gun.hpp
  bullet.hpp enemy.hpp explosion.hpp gameManager.hpp
)
target_include_directories(gamelogic PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(gamelogic PUBLIC Qt6::Core)   # QPointF, QRandomGenerator live in Core


qt_add_executable(jeu main.cpp)
target_link_libraries(jeu PRIVATE gamelogic Qt6::Widgets)

qt_add_resources(jeu "images"
  PREFIX "/"
  FILES
    images/car.png
    images/gun.png
    images/enemy.png
    images/enemy2.png
    images/explosion.png
    images/ground.png
    images/menu.png
)


option(SCT_BUILD_TESTS "Build the tests" ON)
if(SCT_BUILD_TESTS)
  enable_testing()          
  add_subdirectory(tests)
endif()