file(READ "${CMAKE_CURRENT_LIST_DIR}/pack.json" PACK_JSON)
string(JSON PACK_NAME GET "${PACK_JSON}" name)

add_library(${PACK_NAME} STATIC
	src/rigLayoutComponent.cpp
	src/rigLayoutComponent.h
	src/LayoutLayers.cpp
	src/LayoutLayers.h
	src/CBookBinding.h
	src/CBookPublication.h
	src/CCoverDocument.h
)
target_link_libraries(${PACK_NAME} PUBLIC rigkit)
if(TARGET rigComponent)
	target_link_libraries(${PACK_NAME} PUBLIC rigComponent)
endif()
if(TARGET rigStoryComponent)
	target_link_libraries(${PACK_NAME} PUBLIC rigStoryComponent)
endif()
target_include_directories(${PACK_NAME} PUBLIC
	$<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/src>
)
message(STATUS "Configured pack: ${PACK_NAME}")
