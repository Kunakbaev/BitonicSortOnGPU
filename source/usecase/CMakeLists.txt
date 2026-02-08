
function(create_usecase_target target_name source_file)
  add_executable(${target_name} ${source_file})
  set_target_properties(${target_name} PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${BUILD_DIR_PATH}")
  target_link_libraries(${target_name} PRIVATE my_loglib my_project_includes)
endfunction()

create_usecase_target(cpu_bitonic_sort cpu_bitonic_sort.cpp)
create_usecase_target(std_sort std_sort.cpp)
# create_usecase_target(gpu_bitonic_sort gpu_bitonic_sort.cpp)
