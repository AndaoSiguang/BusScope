find_package(Qt6 REQUIRED COMPONENTS Test)

qt_add_executable(tst_packet_table_model)
target_sources(tst_packet_table_model
    PRIVATE
        tst_packet_table_model.cpp
)

target_link_libraries(tst_packet_table_model PRIVATE Qt6::Test busscopecore)

add_test(NAME tst_packet_table_model COMMAND tst_packet_table_model)
