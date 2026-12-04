add_executable(lab_03 main.cpp)
target_link_libraries(lab_03 PRIVATE lab_02_linked_list project_warnings)
target_sources(lab_03 PRIVATE FILE_SET CXX_MODULES FILES src/sorting.cppm)

find_package(OpenMP QUIET COMPONENTS CXX)
if(OpenMP_CXX_FOUND)
    target_link_libraries(lab_03 PRIVATE OpenMP::OpenMP_CXX)
endif()
