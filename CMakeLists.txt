cmake_minimum_required(VERSION 3.14)
project(CPCL VERSION 4.0.0 LANGUAGES CXX)
add_library(CPCL INTERFACE)
add_library(CPCL::CPCL ALIAS CPCL)
set_target_properties(CPCL PROPERTIES EXPORT_NAME CPCL)
target_include_directories(CPCL INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>)
target_compile_features(CPCL INTERFACE cxx_std_17)
option(CPCL_BUILD_TESTS "Build CPCL tests" ON)
if(CPCL_BUILD_TESTS)
    enable_testing()
    find_package(Python3 COMPONENTS Interpreter REQUIRED)
    add_executable(cpcl_prime_sieve_test tests/prime_sieve_test.cpp)
    target_link_libraries(cpcl_prime_sieve_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_prime_sieve_unit_test COMMAND cpcl_prime_sieve_test)
    add_executable(cpcl_prime_sieve_problem tests/prime_sieve_runner.cpp)
    target_link_libraries(cpcl_prime_sieve_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_prime_sieve_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_prime_sieve_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_prime_sieve_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/prime-sieve-problem --timeout 2)
    add_executable(cpcl_prime_sieve_submission_oj submissions/linear-sieve.cpp)
    add_executable(cpcl_prime_sieve_submission submissions/linear-sieve.cpp)
    target_compile_definitions(cpcl_prime_sieve_submission PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_prime_sieve_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_prime_sieve_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/prime-sieve-problem --timeout 2)

    add_executable(cpcl_phi_mobius_test tests/phi_mobius_test.cpp)
    target_link_libraries(cpcl_phi_mobius_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_phi_mobius_unit_test COMMAND cpcl_phi_mobius_test)
    add_executable(cpcl_phi_mobius_problem tests/phi_mobius_runner.cpp)
    target_link_libraries(cpcl_phi_mobius_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_phi_mobius_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_phi_mobius_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_phi_mobius_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/phi-mobius-problem --timeout 2)
    add_executable(cpcl_phi_mobius_submission_oj submissions/phi-mobius-sieve.cpp)
    add_executable(cpcl_phi_mobius_submission submissions/phi-mobius-sieve.cpp)
    target_compile_definitions(cpcl_phi_mobius_submission PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_phi_mobius_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_phi_mobius_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/phi-mobius-problem --timeout 2)

    add_executable(cpcl_euclid_test tests/euclid_test.cpp)
    target_link_libraries(cpcl_euclid_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_euclid_unit_test COMMAND cpcl_euclid_test)
    add_executable(cpcl_euclid_problem tests/euclid_runner.cpp)
    target_link_libraries(cpcl_euclid_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_euclid_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_euclid_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_euclid_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/euclid-problem --timeout 2)
    add_executable(cpcl_euclid_submission_oj submissions/euclidean-algorithms.cpp)
    add_executable(cpcl_euclid_submission submissions/euclidean-algorithms.cpp)
    target_compile_definitions(cpcl_euclid_submission PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_euclid_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_euclid_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/euclid-problem --timeout 2)

    add_executable(cpcl_modular_arithmetic_test tests/modular_arithmetic_test.cpp)
    target_link_libraries(cpcl_modular_arithmetic_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_modular_arithmetic_unit_test COMMAND cpcl_modular_arithmetic_test)
    add_executable(cpcl_modular_arithmetic_problem tests/modular_arithmetic_runner.cpp)
    target_link_libraries(cpcl_modular_arithmetic_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_modular_arithmetic_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_modular_arithmetic_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_modular_arithmetic_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/modular-arithmetic-problem --timeout 2)
    add_executable(cpcl_modular_arithmetic_submission_oj submissions/modular-arithmetic.cpp)
    add_executable(cpcl_modular_arithmetic_submission submissions/modular-arithmetic.cpp)
    target_compile_definitions(cpcl_modular_arithmetic_submission PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_modular_arithmetic_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_modular_arithmetic_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/modular-arithmetic-problem --timeout 2)

    add_executable(cpcl_dsu_test tests/dsu_test.cpp)
    target_link_libraries(cpcl_dsu_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_dsu_unit_test COMMAND cpcl_dsu_test)
    add_executable(cpcl_dsu_problem tests/dsu_runner.cpp)
    target_link_libraries(cpcl_dsu_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_dsu_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_dsu_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_dsu_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/dsu-problem --timeout 2)
    add_executable(cpcl_bit_test tests/bit_test.cpp)
    target_link_libraries(cpcl_bit_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_bit_unit_test COMMAND cpcl_bit_test)
    add_executable(cpcl_bit_problem tests/bit_runner.cpp)
    target_link_libraries(cpcl_bit_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_bit_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_bit_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_bit_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/bit-problem --timeout 2)
    add_executable(cpcl_segment_tree_test tests/segment_tree_test.cpp)
    target_link_libraries(cpcl_segment_tree_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_segment_tree_unit_test COMMAND cpcl_segment_tree_test)
    add_executable(cpcl_lazy_segment_tree_test tests/lazy_segment_tree_test.cpp)
    target_link_libraries(cpcl_lazy_segment_tree_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_lazy_segment_tree_unit_test COMMAND cpcl_lazy_segment_tree_test)
    add_executable(cpcl_lazy_segment_tree_problem tests/lazy_segment_tree_runner.cpp)
    target_link_libraries(cpcl_lazy_segment_tree_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_lazy_segment_tree_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_lazy_segment_tree_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_lazy_segment_tree_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/lazy-segment-tree-problem --timeout 2)
    add_executable(cpcl_segment_tree_problem tests/segment_tree_runner.cpp)
    target_link_libraries(cpcl_segment_tree_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_segment_tree_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_segment_tree_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_segment_tree_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/segment-tree-affine --timeout 2)
    add_executable(cpcl_segment_tree_submission_oj submissions/segment-tree-dynamic-range-minimum.cpp)
    add_executable(cpcl_segment_tree_submission submissions/segment-tree-dynamic-range-minimum.cpp)
    target_compile_definitions(cpcl_segment_tree_submission PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_segment_tree_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_segment_tree_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/segment-tree-problem --timeout 2)
    # Compile the same source without test-only file I/O or CPCL include paths.
    add_executable(cpcl_bit_submission_oj submissions/bit-dynamic-range-sum.cpp)
    add_executable(cpcl_bit_submission submissions/bit-dynamic-range-sum.cpp)
    target_compile_definitions(cpcl_bit_submission PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_bit_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_bit_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/bit-problem --timeout 2)

    add_executable(cpcl_sparse_table_test tests/sparse_table_test.cpp)
    target_link_libraries(cpcl_sparse_table_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_sparse_table_unit_test COMMAND cpcl_sparse_table_test)
    add_executable(cpcl_sparse_table_problem tests/sparse_table_runner.cpp)
    target_link_libraries(cpcl_sparse_table_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_sparse_table_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_sparse_table_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_sparse_table_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/sparse-table-problem --timeout 2)
    # The OJ target is compiled without CPCL include paths; the test target
    # enables fixture-based file redirection for the same standalone source.
    add_executable(cpcl_sparse_table_submission_oj submissions/sparse-table-static-range-min-max.cpp)
    add_executable(cpcl_sparse_table_submission submissions/sparse-table-static-range-min-max.cpp)
    target_compile_definitions(cpcl_sparse_table_submission PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_sparse_table_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_sparse_table_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/sparse-table-problem --timeout 2)
    add_executable(cpcl_dinic_test tests/dinic_test.cpp)
    target_link_libraries(cpcl_dinic_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_dinic_unit_test COMMAND cpcl_dinic_test)
    add_executable(cpcl_dinic_problem tests/dinic_runner.cpp)
    target_link_libraries(cpcl_dinic_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_dinic_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_dinic_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_dinic_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/dinic-problem --timeout 2)
    add_executable(cpcl_dinic_submission_oj submissions/dinic-maximum-flow.cpp)
    add_executable(cpcl_dinic_submission submissions/dinic-maximum-flow.cpp)
    target_compile_definitions(cpcl_dinic_submission PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_dinic_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_dinic_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/dinic-problem --timeout 2)

    add_executable(cpcl_mcmf_test tests/mcmf_test.cpp)
    target_link_libraries(cpcl_mcmf_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_mcmf_unit_test COMMAND cpcl_mcmf_test)
    add_executable(cpcl_mcmf_problem tests/mcmf_runner.cpp)
    target_link_libraries(cpcl_mcmf_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_mcmf_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_mcmf_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_mcmf_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/mcmf-problem --timeout 2)
    add_executable(cpcl_mcmf_submission_oj submissions/min-cost-max-flow.cpp)
    add_executable(cpcl_mcmf_submission submissions/min-cost-max-flow.cpp)
    target_compile_definitions(cpcl_mcmf_submission PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_mcmf_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_mcmf_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/mcmf-problem --timeout 2)

    add_executable(cpcl_tarjan_test tests/tarjan_test.cpp)
    target_link_libraries(cpcl_tarjan_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_tarjan_unit_test COMMAND cpcl_tarjan_test)
    add_executable(cpcl_tarjan_problem tests/tarjan_runner.cpp)
    target_link_libraries(cpcl_tarjan_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_tarjan_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_tarjan_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_tarjan_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/tarjan-problem --timeout 2)
    # The standalone TwoSAT submission is validated with a checker because
    # any satisfying assignment is accepted by the problem.
    add_executable(cpcl_tarjan_submission_oj submissions/two-sat.cpp)
    add_test(NAME cpcl_tarjan_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/check_two_sat.py
                $<TARGET_FILE:cpcl_tarjan_submission_oj>
                ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/tarjan-problem/01.in
                ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/tarjan-problem/01.ans)

    add_executable(cpcl_dijkstra_test tests/dijkstra_test.cpp)
    target_link_libraries(cpcl_dijkstra_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_dijkstra_unit_test COMMAND cpcl_dijkstra_test)
    add_executable(cpcl_dijkstra_problem tests/dijkstra_runner.cpp)
    target_link_libraries(cpcl_dijkstra_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_dijkstra_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_dijkstra_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_dijkstra_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/dijkstra-problem --timeout 2)
    add_executable(cpcl_dijkstra_submission_oj submissions/dijkstra-shortest-routes.cpp)
    add_executable(cpcl_dijkstra_submission submissions/dijkstra-shortest-routes.cpp)
    target_compile_definitions(cpcl_dijkstra_submission PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_dijkstra_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_dijkstra_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/dijkstra-problem --timeout 2)
    add_executable(cpcl_tree_diameter_test tests/tree_diameter_test.cpp)
    target_link_libraries(cpcl_tree_diameter_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_tree_diameter_unit_test COMMAND cpcl_tree_diameter_test)
    add_executable(cpcl_tree_diameter_problem tests/tree_diameter_runner.cpp)
    target_link_libraries(cpcl_tree_diameter_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_tree_diameter_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_tree_diameter_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_tree_diameter_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/tree-diameter-problem --timeout 2)
    add_executable(cpcl_tree_diameter_submission_oj submissions/tree-diameter.cpp)
    add_executable(cpcl_tree_diameter_submission submissions/tree-diameter.cpp)
    target_compile_definitions(cpcl_tree_diameter_submission PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_tree_diameter_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_tree_diameter_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/tree-diameter-problem --timeout 2)
    add_executable(cpcl_lca_test tests/lca_test.cpp)
    target_link_libraries(cpcl_lca_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_lca_unit_test COMMAND cpcl_lca_test)
    add_executable(cpcl_lca_problem tests/lca_runner.cpp)
    target_link_libraries(cpcl_lca_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_lca_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_lca_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_lca_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/lca-problem --timeout 2)
    add_executable(cpcl_lca_submission_oj submissions/lca-company-queries-ii.cpp)
    add_executable(cpcl_lca_submission submissions/lca-company-queries-ii.cpp)
    target_compile_definitions(cpcl_lca_submission PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_lca_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_lca_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/lca-problem --timeout 2)

    add_executable(cpcl_euler_tour_test tests/euler_tour_test.cpp)
    target_link_libraries(cpcl_euler_tour_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_euler_tour_unit_test COMMAND cpcl_euler_tour_test)
    add_executable(cpcl_euler_tour_problem tests/euler_tour_runner.cpp)
    target_link_libraries(cpcl_euler_tour_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_euler_tour_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_euler_tour_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_euler_tour_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/euler-tour-problem --timeout 2)
    add_executable(cpcl_euler_tour_submission_oj submissions/subtree-queries.cpp)
    add_executable(cpcl_euler_tour_submission submissions/subtree-queries.cpp)
    target_compile_definitions(cpcl_euler_tour_submission PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_euler_tour_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_euler_tour_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/euler-tour-problem --timeout 2)

    add_executable(cpcl_hld_test tests/heavy_light_decomposition_test.cpp)
    target_link_libraries(cpcl_hld_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_hld_unit_test COMMAND cpcl_hld_test)
    add_executable(cpcl_hld_problem tests/heavy_light_decomposition_runner.cpp)
    target_link_libraries(cpcl_hld_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_hld_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_hld_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_hld_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/hld-problem --timeout 2)
    add_executable(cpcl_hld_submission_oj submissions/path-queries-ii.cpp)
    add_executable(cpcl_hld_submission submissions/path-queries-ii.cpp)
    target_compile_definitions(cpcl_hld_submission PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_hld_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_hld_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/hld-problem --timeout 2)

    add_executable(cpcl_matrix_test tests/matrix_test.cpp)
    target_link_libraries(cpcl_matrix_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_matrix_unit_test COMMAND cpcl_matrix_test)
    add_executable(cpcl_matrix_problem tests/matrix_runner.cpp)
    target_link_libraries(cpcl_matrix_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_matrix_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_matrix_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_matrix_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/matrix-problem --timeout 2)
    add_executable(cpcl_matrix_submission_oj submissions/matrix-multiplication-and-exponentiation.cpp)
    add_executable(cpcl_matrix_submission submissions/matrix-multiplication-and-exponentiation.cpp)
    target_compile_definitions(cpcl_matrix_submission PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_matrix_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_matrix_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/matrix-problem --timeout 2)
    add_executable(cpcl_gaussian_elimination_test tests/gaussian_elimination_test.cpp)
    target_link_libraries(cpcl_gaussian_elimination_test PRIVATE CPCL::CPCL)
    add_test(NAME cpcl_gaussian_elimination_unit_test COMMAND cpcl_gaussian_elimination_test)
    add_executable(cpcl_gaussian_elimination_problem tests/gaussian_elimination_runner.cpp)
    target_link_libraries(cpcl_gaussian_elimination_problem PRIVATE CPCL::CPCL)
    target_compile_definitions(cpcl_gaussian_elimination_problem PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_gaussian_elimination_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_gaussian_elimination_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/gaussian-elimination-problem --timeout 2 --float-tolerance 1e-6)
    add_executable(cpcl_gaussian_elimination_submission_oj submissions/gaussian-elimination.cpp)
    add_executable(cpcl_gaussian_elimination_submission submissions/gaussian-elimination.cpp)
    target_compile_definitions(cpcl_gaussian_elimination_submission PRIVATE CPCL_FILE_IO)
    add_test(NAME cpcl_gaussian_elimination_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_gaussian_elimination_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/gaussian-elimination-problem --timeout 2 --float-tolerance 1e-6)
    # Compile and test the untouched reference implementation through a file-I/O wrapper.
    add_executable(cpcl_gaussian_elimination_other_std_oj other_std/gaussian_elimination.cpp)
    target_compile_features(cpcl_gaussian_elimination_other_std_oj PRIVATE cxx_std_17)
    add_executable(cpcl_gaussian_elimination_other_std other_std/gaussian_elimination_file.cpp)
    target_compile_features(cpcl_gaussian_elimination_other_std PRIVATE cxx_std_17)
    add_test(NAME cpcl_gaussian_elimination_other_std_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_gaussian_elimination_other_std>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/gaussian-elimination-std --timeout 2 --float-tolerance 1e-6)
    add_test(NAME cpcl_gaussian_elimination_xor_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_gaussian_elimination_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/gaussian-xor-problem --timeout 2)
    add_test(NAME cpcl_gaussian_elimination_xor_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_gaussian_elimination_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/gaussian-xor-problem --timeout 2)
    add_test(NAME cpcl_gaussian_elimination_determinant_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_gaussian_elimination_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/gaussian-determinant-problem --timeout 2 --float-tolerance 1e-6)
    add_test(NAME cpcl_gaussian_elimination_determinant_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_gaussian_elimination_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/gaussian-determinant-problem --timeout 2 --float-tolerance 1e-6)
    add_test(NAME cpcl_gaussian_elimination_modular_problem_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_gaussian_elimination_problem>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/gaussian-modular-problem --timeout 2)
    add_test(NAME cpcl_gaussian_elimination_modular_submission_tests
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/tests/compare.py
                $<TARGET_FILE:cpcl_gaussian_elimination_submission>
                --data ${CMAKE_CURRENT_SOURCE_DIR}/tests/data/gaussian-modular-problem --timeout 2)
endif()
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
set(CPCL_CMAKE_INSTALL_DIR ${CMAKE_INSTALL_LIBDIR}/cmake/CPCL)
configure_package_config_file(cmake/CPCLConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/CPCLConfig.cmake
    INSTALL_DESTINATION ${CPCL_CMAKE_INSTALL_DIR})
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/CPCLConfigVersion.cmake
    VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(TARGETS CPCL EXPORT CPCLTargets)
install(EXPORT CPCLTargets NAMESPACE CPCL:: DESTINATION ${CPCL_CMAKE_INSTALL_DIR})
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/CPCLConfig.cmake
              ${CMAKE_CURRENT_BINARY_DIR}/CPCLConfigVersion.cmake
        DESTINATION ${CPCL_CMAKE_INSTALL_DIR})
