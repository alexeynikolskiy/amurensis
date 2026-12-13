
set(IRIBERRI_SOURCES iri_log.c iri_draw.c iri_image.c)

if(WIN32)
    set(IRIBERRI_FRONTEND iri_frontend_windows.c)
elseif(UNIX AND NOT APPLE)
    set(IRIBERRI_FRONTEND iri_frontend_linux.c)
elseif(APPLE)
    set(IRIBERRI_FRONTEND iri_frontend_mac.c)
endif()

add_library(iriberri ${IRIBERRI_SOURCES} ${IRIBERRI_FRONTEND})

target_include_directories(iriberri PUBLIC ${CMAKE_SOURCE_DIR}/src/include)
