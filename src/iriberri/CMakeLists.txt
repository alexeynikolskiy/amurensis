add_library(iriberri iri_log.c iri_draw.c)

target_include_directories(iriberri PUBLIC ${CMAKE_SOURCE_DIR}/src/include)
