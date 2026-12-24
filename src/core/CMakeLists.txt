add_library(busscopecore STATIC)

target_sources(busscopecore
    PRIVATE
        mainwindow.cpp
        models/packet_table_model.cpp
        models/fake_data_source.cpp
    PUBLIC
        FILE_SET HEADERS
            BASE_DIRS .
            FILES
                mainwindow.h
                models/packet_record.h
                models/packet_table_model.h
                models/fake_data_source.h
)

target_link_libraries(busscopecore PUBLIC Qt6::Widgets)
