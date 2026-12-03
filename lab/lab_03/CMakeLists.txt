find_package(OpenMP REQUIRED COMPONENTS CXX)

add_executable(lab_03 main.cpp)
target_link_libraries(lab_03 PRIVATE lab_02_linked_list OpenMP::OpenMP_CXX)
target_sources(lab_03 PRIVATE FILE_SET CXX_MODULES FILES src/sorting.cppm)
