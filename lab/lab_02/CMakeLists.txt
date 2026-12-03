project(lab_02 LANGUAGES CXX)

add_library(lab_02_linked_list STATIC)
target_sources(lab_02_linked_list
    PUBLIC
    FILE_SET CXX_MODULES FILES
    src/linked_list.cppm
)

add_executable(${PROJECT_NAME} main.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE lab_02_linked_list)

target_sources(${PROJECT_NAME}
    PUBLIC
    FILE_SET CXX_MODULES FILES
    src/sorted_merge.cppm
)
