cmake_minimum_required(VERSION 3.10)

if(CMAKE_HOST_SYSTEM_NAME MATCHES "CYGWIN|Linux")
  set(CMAKE_SYSTEM_NAME Windows)
  set(CMAKE_C_COMPILER x86_64-w64-mingw32-gcc)
  set(CMAKE_CXX_COMPILER x86_64-w64-mingw32-g++)
  set(PKG_CONFIG_EXECUTABLE x86_64-w64-mingw32-pkg-config)
endif()

project(bdasrc)

set(CMAKE_CXX_STANDARD 11)

if(MSVC)
  if(CMAKE_CL_64)
    set(GST_ROOT $ENV{GSTREAMER_1_0_ROOT_MSVC_X86_64})
  else()
    set(GST_ROOT $ENV{GSTREAMER_1_0_ROOT_MSVC_X86})
  endif()
  set(BDA_LIBRARIES
    gstbase-1.0.lib
    gstreamer-1.0.lib
    glib-2.0.lib
    gobject-2.0.lib
    quartz.lib
    strmiids.lib
  )
  set(BDA_INCLUDES
    include
    ${GST_ROOT}/include/glib-2.0
    ${GST_ROOT}/include/gstreamer-1.0
    ${GST_ROOT}/lib/gstreamer-1.0/include
    ${GST_ROOT}/lib/glib-2.0/include
  )
  link_directories(${GST_ROOT}/lib)
else()
  find_package(PkgConfig REQUIRED)
  pkg_search_module(GSTREAMER REQUIRED gstreamer-1.0)
  pkg_search_module(GSTREAMER_BASE REQUIRED gstreamer-base-1.0)
  set(BDA_LIBRARIES
    ksguid ole32 oleaut32 quartz strmiids uuid
    ${GSTREAMER_LIBRARIES}
    ${GSTREAMER_BASE_LIBRARIES}
  )
  set(BDA_INCLUDES
    ${GSTREAMER_INCLUDE_DIRS}
    ${GSTREAMER_BASE_INCLUDE_DIRS}
  )
  add_definitions(-Wall -Wextra)
  # Strip symbols and the Windows SDK libraries' debug info from release builds
  set(CMAKE_SHARED_LINKER_FLAGS_RELEASE "${CMAKE_SHARED_LINKER_FLAGS_RELEASE} -s")
endif()

add_definitions(
  "-DVERSION=\"0.0.1\""
  "-DGST_LICENSE=\"LGPL\""
  "-DGST_PACKAGE_NAME=\"GStreamer BDA Plugin\""
  "-DGST_PACKAGE_ORIGIN=\"https://github.com/raipe/gst-bda\""
  "-DPACKAGE=\"gstreamer\""
  "-DGST_DISABLE_DEPRECATED"
)

set(BDA_SRC
  gstbda.cpp
  gstbdagrabber.h
  gstbdagrabber.cpp
  gstbdasrc.h
  gstbdasrc.cpp
  gstbdautil.h
  gstbdautil.cpp
  gstbdatypes.h
)

add_library(${PROJECT_NAME} SHARED
  ${BDA_SRC}
)

# GStreamer derives the plugin descriptor symbol from the file name:
# gstbda.dll -> gst_plugin_bda_get_desc (must match GST_PLUGIN_DEFINE in gstbda.cpp)
set_target_properties(${PROJECT_NAME} PROPERTIES
  OUTPUT_NAME gstbda
  PREFIX ""
)

target_include_directories(${PROJECT_NAME}
  PRIVATE ${BDA_INCLUDES}
)

target_link_libraries(${PROJECT_NAME}
  PRIVATE ${BDA_LIBRARIES}
)
