add_library(busscopecore STATIC)

target_sources(busscopecore
    PRIVATE mainwindow.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS .
            FILES mainwindow.h
)

target_link_libraries(busscopecore PUBLIC Qt6::Widgets)
