project(lab_02 LANGUAGES CXX)

add_library(lab_02_linked_list STATIC)
target_sources(lab_02_linked_list
    PUBLIC
    FILE_SET CXX_MODULES FILES
    src/linked_list.cppm
)
target_link_libraries(lab_02_linked_list PRIVATE project_warnings)

add_executable(${PROJECT_NAME} main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE lab_02_linked_list project_warnings)

target_sources(${PROJECT_NAME}
    PUBLIC
    FILE_SET CXX_MODULES FILES
    src/sorted_merge.cppm
)
