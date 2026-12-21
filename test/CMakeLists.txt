##======================================================================================================================
##  MEATBALLS - Algebra simple as 1, 2, 3
##  Copyright : MEATBALLS Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
copa_setup_test_targets()
add_custom_target(meatballs-bench COMMENT "[meatballs] - Building the benchmarks")

copa_glob_unit(QUIET PATTERN "unit/*.cpp" INTERFACE meatballs_tests)
copa_glob_unit(QUIET PATTERN "doc/*/*.cpp" INTERFACE meatballs_tests)

add_library(meatballs_tests_config INTERFACE)
target_link_libraries(meatballs_tests_config INTERFACE meatballs_tests)
target_include_directories(meatballs_tests_config INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/config/unit)
copa_glob_unit(QUIET PATTERN "config/unit/*.cpp" INTERFACE meatballs_tests_config)

add_library(meatballs_docs_config INTERFACE)
target_link_libraries(meatballs_docs_config INTERFACE meatballs_tests)
target_include_directories(meatballs_docs_config INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/config/doc)
copa_glob_unit(QUIET PATTERN "config/doc/*.cpp" INTERFACE meatballs_docs_config)

enable_language(C)

add_library(meatballs_cblas_test SHARED EXCLUDE_FROM_ALL ${PROJECT_SOURCE_DIR}/src/cblas.cpp)
target_link_libraries(meatballs_cblas_test PRIVATE meatballs_tests)

add_executable(unit.cblas.exe EXCLUDE_FROM_ALL cblas/oracle.cpp)
target_link_libraries(unit.cblas.exe PRIVATE meatballs_tests ${CMAKE_DL_LIBS})
target_compile_options(unit.cblas.exe PRIVATE $<$<CXX_COMPILER_ID:Clang,AppleClang>:-fno-sanitize=function>)
target_compile_definitions(unit.cblas.exe PRIVATE MEATBALLS_CBLAS_LIBRARY="$<TARGET_FILE:meatballs_cblas_test>")
set_property(TARGET unit.cblas.exe PROPERTY RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/unit")
add_dependencies(unit.cblas.exe meatballs_cblas_test)
add_dependencies(${PROJECT_TEST_TARGET} unit.cblas.exe)
add_test(NAME unit.cblas.exe COMMAND $<TARGET_FILE:unit.cblas.exe>)

add_executable(unit.cblas.fortran.exe EXCLUDE_FROM_ALL cblas/fortran.cpp ${PROJECT_SOURCE_DIR}/src/cblas.cpp)
target_link_libraries(unit.cblas.fortran.exe PRIVATE meatballs_tests)
set_property(TARGET unit.cblas.fortran.exe PROPERTY RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/unit")
add_dependencies(${PROJECT_TEST_TARGET} unit.cblas.fortran.exe)
add_test(NAME unit.cblas.fortran.exe COMMAND $<TARGET_FILE:unit.cblas.fortran.exe>)

add_executable(unit.cblas.preconditions.exe EXCLUDE_FROM_ALL cblas/preconditions.cpp
                                                             ${PROJECT_SOURCE_DIR}/src/cblas.cpp)
target_compile_options(unit.cblas.preconditions.exe PRIVATE -UNDEBUG)
target_include_directories(unit.cblas.preconditions.exe PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/config/unit)
target_link_libraries(unit.cblas.preconditions.exe PRIVATE meatballs_tests)
set_property(TARGET unit.cblas.preconditions.exe PROPERTY RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/unit")
add_dependencies(${PROJECT_TEST_TARGET} unit.cblas.preconditions.exe)
add_test(NAME unit.cblas.preconditions.exe COMMAND $<TARGET_FILE:unit.cblas.preconditions.exe>)

add_executable(doc.reference.cblas.exe EXCLUDE_FROM_ALL doc/reference/cblas.c)
target_link_libraries(doc.reference.cblas.exe PRIVATE meatballs_cblas_test)
target_link_options(doc.reference.cblas.exe PRIVATE $<TARGET_PROPERTY:meatballs_tests,INTERFACE_LINK_OPTIONS>)
target_include_directories(doc.reference.cblas.exe PRIVATE ${PROJECT_SOURCE_DIR}/include)
set_property(TARGET doc.reference.cblas.exe PROPERTY RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}/unit")
add_dependencies(${PROJECT_TEST_TARGET} doc.reference.cblas.exe)
add_test(NAME doc.reference.cblas.exe COMMAND $<TARGET_FILE:doc.reference.cblas.exe>)
set_tests_properties(doc.reference.cblas.exe PROPERTIES PASS_REGULAR_EXPRESSION "y = 6 15")

if(TARGET tts::benchmarks)
  target_link_libraries(meatballs_bench INTERFACE tts::benchmarks)
else()
  find_path(MEATBALLS_NANOBENCH_INCLUDE_DIR nanobench.h)
  if(MEATBALLS_NANOBENCH_INCLUDE_DIR)
    target_include_directories(meatballs_bench SYSTEM INTERFACE ${MEATBALLS_NANOBENCH_INCLUDE_DIR})
  endif()
endif()

if(TARGET tts::benchmarks OR MEATBALLS_NANOBENCH_INCLUDE_DIR)
  copa_glob_unit(
    QUIET
    PATTERN "benchmarks/*.cpp"
    DESTINATION benchmarks
    INTERFACE meatballs_bench
    TARGET meatballs-bench)
endif()
