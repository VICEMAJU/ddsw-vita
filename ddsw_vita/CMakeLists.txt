cmake_minimum_required(VERSION 3.20)
project(ddsw_vita C CXX)

include("$ENV{VITASDK}/share/vita.cmake" REQUIRED)

set(CMAKE_C_FLAGS   "-Wl,-q -O2 -ftree-vectorize")
set(CMAKE_CXX_FLAGS "${CMAKE_C_FLAGS}")

add_executable(${PROJECT_NAME}
  vita/main.c
  vita/jni_bridge.c
  vita/audio.c
  vita/input.c
  vita/stubs/android_stubs.c
  vita/stubs/java_stubs.c
)

target_link_libraries(${PROJECT_NAME}
  SceDisplay_stub
  SceGxm_stub
  SceLibKernel_stub
  SceCtrl_stub
  SceTouch_stub
  SceAudio_stub
  z
  m
  c
)

vita_create_self(${PROJECT_NAME}.self ${PROJECT_NAME})
vita_create_vpk(${PROJECT_NAME}.vpk ${CMAKE_SOURCE_DIR}/sce_sys/param.sfo
  ${PROJECT_NAME}.self
  FILE lib/libDunDef-Android.so lib/libDunDef-Android.so
  FILE sce_sys/icon0.png sce_sys/icon0.png
)
