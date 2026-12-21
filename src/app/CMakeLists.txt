include(GNUInstallDirs)

qt_add_executable(busscope WIN32 MACOSX_BUNDLE)

target_sources(busscope PRIVATE main.cpp)
target_link_libraries(busscope PRIVATE busscopecore)

install(TARGETS busscope
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET busscope
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
