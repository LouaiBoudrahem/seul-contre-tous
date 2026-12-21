qt_add_executable(test_game test_game.cpp)
target_link_libraries(test_game PRIVATE gamelogic Qt6::Test)

add_test(NAME game.logic COMMAND test_game)  
set_tests_properties(game.logic PROPERTIES
  TIMEOUT 30
  # Windows: let the test .exe find Qt6Core.dll / Qt6Test.dll when run from a plain terminal
  ENVIRONMENT_MODIFICATION "PATH=path_list_prepend:$<TARGET_FILE_DIR:Qt6::Core>"
)