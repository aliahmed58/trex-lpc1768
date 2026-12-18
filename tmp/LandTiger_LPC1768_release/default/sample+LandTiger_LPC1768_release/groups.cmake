# groups.cmake

# group startup_file
add_library(Group_startup_file OBJECT
  "${SOLUTION_ROOT}/Source/startup_LPC17xx.s"
)
target_include_directories(Group_startup_file PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
)
target_compile_definitions(Group_startup_file PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_startup_file_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_startup_file_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)
target_compile_options(Group_startup_file PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
target_link_libraries(Group_startup_file PUBLIC
  Group_startup_file_ABSTRACTIONS
)
set(COMPILE_DEFINITIONS
  LPC175x_6x
)
cbuild_set_defines(AS_ARM COMPILE_DEFINITIONS)
set_source_files_properties("${SOLUTION_ROOT}/Source/startup_LPC17xx.s" PROPERTIES
  COMPILE_FLAGS "${COMPILE_DEFINITIONS}"
)

# group main
add_library(Group_main OBJECT
  "${SOLUTION_ROOT}/Source/sample.c"
)
target_include_directories(Group_main PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
)
target_compile_definitions(Group_main PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_main_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_main_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)
target_compile_options(Group_main PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
target_link_libraries(Group_main PUBLIC
  Group_main_ABSTRACTIONS
)

# group lib_SoC_board
add_library(Group_lib_SoC_board OBJECT
  "${SOLUTION_ROOT}/Source/system_LPC17xx.c"
)
target_include_directories(Group_lib_SoC_board PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
)
target_compile_definitions(Group_lib_SoC_board PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_lib_SoC_board_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_lib_SoC_board_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)
target_compile_options(Group_lib_SoC_board PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
target_link_libraries(Group_lib_SoC_board PUBLIC
  Group_lib_SoC_board_ABSTRACTIONS
)

# group timer
add_library(Group_timer OBJECT
  "${SOLUTION_ROOT}/Source/timer/IRQ_timer.c"
  "${SOLUTION_ROOT}/Source/timer/lib_timer.c"
)
target_include_directories(Group_timer PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
  "${SOLUTION_ROOT}/Source/timer"
)
target_compile_definitions(Group_timer PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_timer_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_timer_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)
target_compile_options(Group_timer PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
target_link_libraries(Group_timer PUBLIC
  Group_timer_ABSTRACTIONS
)

# group GLCD
add_library(Group_GLCD OBJECT
  "${SOLUTION_ROOT}/Source/GLCD/AsciiLib.c"
  "${SOLUTION_ROOT}/Source/GLCD/GLCD.c"
  "${SOLUTION_ROOT}/Source/GLCD/HzLib.c"
)
target_include_directories(Group_GLCD PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
  "${SOLUTION_ROOT}/Source/GLCD"
)
target_compile_definitions(Group_GLCD PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
target_compile_options(Group_GLCD PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
set(CC_OPTIONS_FLAGS)
cbuild_set_options_flags(CC "debug" "on" "" "" CC_OPTIONS_FLAGS)
separate_arguments(CC_OPTIONS_FLAGS)
set_source_files_properties("${SOLUTION_ROOT}/Source/GLCD/AsciiLib.c" PROPERTIES
  COMPILE_OPTIONS "${CC_OPTIONS_FLAGS}"
)
set(CC_OPTIONS_FLAGS)
cbuild_set_options_flags(CC "none" "on" "" "" CC_OPTIONS_FLAGS)
separate_arguments(CC_OPTIONS_FLAGS)
set_source_files_properties("${SOLUTION_ROOT}/Source/GLCD/GLCD.c" PROPERTIES
  COMPILE_OPTIONS "${CC_OPTIONS_FLAGS}"
)
set(CC_OPTIONS_FLAGS)
cbuild_set_options_flags(CC "debug" "on" "" "" CC_OPTIONS_FLAGS)
separate_arguments(CC_OPTIONS_FLAGS)
set_source_files_properties("${SOLUTION_ROOT}/Source/GLCD/HzLib.c" PROPERTIES
  COMPILE_OPTIONS "${CC_OPTIONS_FLAGS}"
)

# group TP
add_library(Group_TP OBJECT
  "${SOLUTION_ROOT}/Source/TouchPanel/TouchPanel.c"
)
target_include_directories(Group_TP PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
  "${SOLUTION_ROOT}/Source/TouchPanel"
)
target_compile_definitions(Group_TP PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
target_compile_options(Group_TP PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
set(CC_OPTIONS_FLAGS)
cbuild_set_options_flags(CC "none" "on" "" "" CC_OPTIONS_FLAGS)
separate_arguments(CC_OPTIONS_FLAGS)
set_source_files_properties("${SOLUTION_ROOT}/Source/TouchPanel/TouchPanel.c" PROPERTIES
  COMPILE_OPTIONS "${CC_OPTIONS_FLAGS}"
)

# group CMSIS_core
add_library(Group_CMSIS_core INTERFACE)
target_include_directories(Group_CMSIS_core INTERFACE
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
  "${SOLUTION_ROOT}/Source/CMSIS_core"
)
target_compile_definitions(Group_CMSIS_core INTERFACE
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_CMSIS_core_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_CMSIS_core_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)

# group util
add_library(Group_util INTERFACE)
target_include_directories(Group_util INTERFACE
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
  "${SOLUTION_ROOT}/Source/util"
)
target_compile_definitions(Group_util INTERFACE
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_util_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_util_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)

# group game
add_library(Group_game OBJECT
  "${SOLUTION_ROOT}/Source/game/game.c"
)
target_include_directories(Group_game PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
  "${SOLUTION_ROOT}/Source/game"
)
target_compile_definitions(Group_game PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_game_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_game_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)
target_compile_options(Group_game PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
target_link_libraries(Group_game PUBLIC
  Group_game_ABSTRACTIONS
)

# group button
add_library(Group_button OBJECT
  "${SOLUTION_ROOT}/Source/button/button.c"
)
target_include_directories(Group_button PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
  "${SOLUTION_ROOT}/Source/button"
)
target_compile_definitions(Group_button PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_button_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_button_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)
target_compile_options(Group_button PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
target_link_libraries(Group_button PUBLIC
  Group_button_ABSTRACTIONS
)

# group rit
add_library(Group_rit OBJECT
  "${SOLUTION_ROOT}/Source/rit/rit.c"
)
target_include_directories(Group_rit PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
  "${SOLUTION_ROOT}/Source/rit"
)
target_compile_definitions(Group_rit PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_rit_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_rit_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)
target_compile_options(Group_rit PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
target_link_libraries(Group_rit PUBLIC
  Group_rit_ABSTRACTIONS
)

# group joystick
add_library(Group_joystick OBJECT
  "${SOLUTION_ROOT}/Source/joystick/joystick.c"
)
target_include_directories(Group_joystick PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_INCLUDE_DIRECTORIES>
  "${SOLUTION_ROOT}/Source/joystick"
)
target_compile_definitions(Group_joystick PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_DEFINITIONS>
)
add_library(Group_joystick_ABSTRACTIONS INTERFACE)
target_link_libraries(Group_joystick_ABSTRACTIONS INTERFACE
  ${CONTEXT}_ABSTRACTIONS
)
target_compile_options(Group_joystick PUBLIC
  $<TARGET_PROPERTY:${CONTEXT},INTERFACE_COMPILE_OPTIONS>
)
target_link_libraries(Group_joystick PUBLIC
  Group_joystick_ABSTRACTIONS
)
