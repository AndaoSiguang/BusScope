add_library(busscopecore STATIC)

target_sources(busscopecore
    PRIVATE
        mainwindow.cpp
        models/packet_table_model.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS .
            FILES
                mainwindow.h
                models/packet_record.h
                models/packet_table_model.h
)

target_link_libraries(busscopecore PUBLIC Qt6::Widgets)
