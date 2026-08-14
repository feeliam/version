set(PRODUCT_COMMIT_TIME "unknown")
set(PRODUCT_COMMIT_ID "unknown")

set(PRODUCT_VERSION_INFO_FILE
    "${CMAKE_CURRENT_SOURCE_DIR}/version_info.cmake")
include("${PRODUCT_VERSION_INFO_FILE}" OPTIONAL)

if(PRODUCT_COMMIT_TIME STREQUAL "")
  set(PRODUCT_COMMIT_TIME "unknown")
endif()
if(PRODUCT_COMMIT_ID STREQUAL "")
  set(PRODUCT_COMMIT_ID "unknown")
endif()

configure_file(
    version_config.h.in
    "${CMAKE_CURRENT_BINARY_DIR}/version_config.h"
    @ONLY)
