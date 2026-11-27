
if(WIN32)
    set(GAME_SOURCES gui_win.c)
elseif(UNIX AND NOT APPLE)
    set(GAME_SOURCES gui_lnx.c)
elseif(APPLE)
    set(GAME_SOURCES gui_mac.c)
endif()

add_executable(game ${GAME_SOURCES})

target_include_directories(game PUBLIC ${CMAKE_SOURCE_DIR}/src/include)
target_link_libraries(game PRIVATE iriberri)

if(UNIX AND NOT APPLE)
    target_link_libraries(game PRIVATE X11)
elseif(APPLE)
    set(GAME_SOURCES gui_mac.c)
endif()

add_custom_command(TARGET game POST_BUILD
    COMMENT "Copying game to ${CMAKE_SOURCE_DIR}/bin/$<CONFIGURATION>/"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_SOURCE_DIR}/bin/${CONFIG_DIR}/"
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:game> "${CMAKE_SOURCE_DIR}/bin/${CONFIG_DIR}/"
)