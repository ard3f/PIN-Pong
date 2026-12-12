if (NOT DEFINED SFML_DIR)
    set(SFML_DIR "D:/VSC/SFML-3.1.0/lib/cmake/SFML")
endif()
find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
add_executable(pinpong_project ${SOURCES})

target_link_libraries(pinpong_project PRIVATE SFML::Graphics SFML::Window SFML::System)
target_link_options(pinpong_project PRIVATE -static-libgcc -static-libstdc++ -static)

if (CMAKE_BUILD_TYPE STREQUAL "Release")
    target_link_options(pinpong_project PRIVATE -mwindows)
endif()

add_custom_command(TARGET pinpong_project POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_RUNTIME_DLLS:pinpong_project>
        $<TARGET_FILE_DIR:pinpong_project>
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_SOURCE_DIR}/Roboto-Black.ttf"
        "$<TARGET_FILE_DIR:pinpong_project>/Roboto-Black.ttf"
    COMMAND_EXPAND_LISTS)